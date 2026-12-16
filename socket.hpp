#include <print>
#include <string_view>
#include <vector>
#include <cstring>
#include <expected>
#include <bit>
#include <cinttypes>

#include "libraries/result_type/result_type.hpp"

#ifdef _WIN64
    #define SOCKET_WRAPPER_WINDOWS_OS
#endif
#ifdef __linux__
    #define SOCKET_WRAPPER_LINUX_OS
#endif

#ifdef SOCKET_WRAPPER_WINDOWS_OS
    #include <winsock2.h>

    namespace Socket {
        using Handle       = SOCKET;
        using SocketLength = int;
        using Size         = int;

        constexpr Handle InvalidHandle = -1;
    };

#endif

#ifdef SOCKET_WRAPPER_LINUX_OS
    #include <sys/socket.h>
    #include <poll.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <errno.h>
    #include <netdb.h>
    #include <sys/ioctl.h>
    #include <sys/types.h>

    namespace Socket {
        using Handle       = int;
        using SocketLength = socklen_t;
        using Size         = ssize_t;

        constexpr Handle InvalidHandle = -1;
    };

#endif

namespace Socket {
    enum class Protocol {
        TCP = IPPROTO_TCP,
        UDP = IPPROTO_UDP
    };

    enum class SocketType {
        Stream   = SOCK_STREAM,
        Datagram = SOCK_DGRAM
    };

    enum class AddressFamily {
        IPv4 = AF_INET
    };

    using Port    = unsigned short;
    using IsAsync = bool;

    using u32 = uint32_t;
    using i32 = int32_t;

    constexpr Size MAX_BUFFER_SIZE = 1 << 15;

    struct Logger {
        template<typename... Types>
        constexpr void info(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void warning(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void debug(std::string_view format, std::string_view parameters, Types&&...);
    };

    template<AddressFamily>
    struct Address {};

    template<>
    struct Address<AddressFamily::IPv4> : public in_addr {
        constexpr Address() : in_addr{} {}
        constexpr Address(unsigned long address) : is_host(false) { *std::bit_cast<u32*>(this) = address; }

        Address(const char*      address) : is_host(true) { *std::bit_cast<u32*>(this) = inet_addr(address); }
        Address(std::string_view address) : is_host(true) { *std::bit_cast<u32*>(this) = inet_addr(address.data()); }

        bool is_host;
    };

    struct HostAddress {
        std::string address;
        Port        port;
    };

    template<AddressFamily>
    struct SocketAddress {};

    template<>
    struct SocketAddress<AddressFamily::IPv4> : public sockaddr_in {
        constexpr SocketAddress();
        inline SocketAddress(Address<AddressFamily::IPv4>, Port port);

        inline HostAddress get_address();
    };

    struct Buffer {
        Size  size   = 0;
        void* p_data = nullptr;

        Buffer() {}

        Buffer(Size size)                     { this->allocate(size); }
        Buffer(Size size, const void* p_data) { this->allocate(size, p_data); }

        ~Buffer();

        Buffer(Buffer&&)           noexcept;
        void operator = (Buffer&&) noexcept;

        void allocate(Size size);
        void allocate(Size size, const void* p_data);
        void deallocate();

        char*       get_data()       { return reinterpret_cast<char*>(this->p_data); }
        const char* get_data() const { return reinterpret_cast<const char*>(this->p_data); }

        constexpr bool is_valid()   { return !this->is_invalid(); }
        constexpr bool is_invalid() { return this->size == 0 | this->p_data == nullptr; }
    };

    struct Error;
};

#ifdef SOCKET_WRAPPER_WINDOWS_OS
    #include "windows/error.hpp"
#endif

#ifdef SOCKET_WRAPPER_LINUX_OS
    #include "linux/error.hpp"
#endif

namespace Socket {
    using Result         = ResultType<Error::Type, Error::Success, Size>;
    using OptionalResult = OptionalResultType<Size, 0, Error::Type, Error::Success, Size>;

    template<AddressFamily address_family, Protocol protocol, SocketType socket_type>
    struct Prototype;

    struct Poll {
        using Timeout = int;

        struct Event {
            using Value = unsigned short;
            enum : Value {
                Read  = POLLIN,
                Write = POLLOUT,

                R_Error            = POLLERR,
                R_ConnectionClosed = POLLHUP,
                R_InvalidSocket    = POLLNVAL
            };
        };

        Handle       handle;
        Event::Value in_event;
        Event::Value out_event;

        constexpr Poll() {}

        template<AddressFamily address_family, Protocol protocol, SocketType socket_type>
        constexpr Poll(Prototype<address_family, protocol, socket_type>& handle, Event::Value in_event);

        constexpr Poll(Handle handle, Event::Value in_event) : handle(handle), in_event(in_event) {}
    };
};

namespace Socket {
    struct CreateReturnValue {
        Result result = Error::Success;
        Handle handle = InvalidHandle;
    };

    template<AddressFamily address_family, Protocol protocol, SocketType socket_type>
    inline CreateReturnValue create();

    inline Result destroy(Handle);

    inline OptionalResult poll(std::vector<Poll>& poll_info, Poll::Timeout);
    inline OptionalResult poll(Poll& poll_info, Poll::Timeout);

    inline OptionalResult send(Handle, const void* p_data, Size size, int flags);

    template<AddressFamily address_family>
    inline OptionalResult send_to(Handle, const void* p_data, Size size, int flags, SocketAddress<address_family>);

    template<AddressFamily address_family>
    inline OptionalResult send_to(Handle, const void* p_data, Size size, int flags, Address<address_family>, Port port);

    inline OptionalResult receive(Handle, void* p_data, Size size, int flags);

    template<AddressFamily address_family>
    struct ReceiveFromReturnValue {
        OptionalResult                result  = Error::Success;
        SocketAddress<address_family> address = {};
    };

    template<AddressFamily address_family>
    inline ReceiveFromReturnValue<address_family> receive_from(Handle, void* p_data, Size size, int flags);

    template<AddressFamily address_family>
    inline Result bind(Handle, SocketAddress<address_family>);

    inline Result listen(Handle, int max_connections);

    template<AddressFamily address_family>
    inline Result connect(Handle, SocketAddress<address_family>);

    template<AddressFamily address_family>
    struct AcceptReturnValue {
        Result                        result  = Error::Success;
        Handle                        handle  = InvalidHandle;
        SocketAddress<address_family> address = {};
    };

    template<AddressFamily address_family>
    inline AcceptReturnValue<address_family> accept(Handle);

    inline Result set_io_mode(Handle, i32 mode, u32 option);

    enum class Level {
        Socket = SOL_SOCKET
    };

    struct Option {
        enum Type {
            Error = SO_ERROR
        };

        template<Type> struct Value {};
    };

    template<Option::Type type>
    struct GetOptionReturnValue {
        Result              result = Error::Success;
        SocketLength        value_length;
        Option::Value<type> value = {};
    };

    template<Option::Type type>
    inline GetOptionReturnValue<type> get_option(Handle, Level);

    Logger logger;
};

#include "logger.hpp"
#include "socket_address.hpp"
#include "buffer.hpp"

#ifdef SOCKET_WRAPPER_WINDOWS_OS
    namespace Socket {
        struct WSA_Library {
            WSAData wsa_data;

            WSA_Library();
            ~WSA_Library();
        };

        WSA_Library wsa_library;
    };

    #include "windows/info.hpp"
    #include "windows/functions.hpp"
#endif

#ifdef SOCKET_WRAPPER_LINUX_OS
    #include "linux/functions.hpp"
#endif

namespace Socket {
    template<AddressFamily address_family, Protocol protocol, SocketType socket_type>
    struct Prototype {
        constexpr static AddressFamily __address_family = address_family;
        constexpr static Protocol      __protocol       = protocol;
        constexpr static SocketType    __socket_type    = socket_type;

        Handle handle = InvalidHandle;

        Prototype();
        Prototype(Handle handle);

        ~Prototype();

        Prototype(Prototype&&)  noexcept;
        void operator = (Prototype&&) noexcept;

        struct PollEventReturnValue {
            Result result = Error::Success;
            Poll   poll_info;
        };

        PollEventReturnValue poll_event(Poll::Event::Value, Poll::Timeout);

        constexpr bool is_valid()   const { return this->handle != InvalidHandle; }
        constexpr bool is_invalid() const { return this->handle == InvalidHandle; }
    };

    template<AddressFamily address_family, Protocol protocol, SocketType socket_type>
    struct Socket {};

    template<AddressFamily address_family, SocketType socket_type>
    struct Socket<address_family, Protocol::TCP, socket_type> : public Prototype<address_family, Protocol::TCP, socket_type> {
        using Prototype     = Prototype<address_family, Protocol::TCP, socket_type>;
        using SocketAddress = SocketAddress<address_family>;
        using Address       = Address<address_family>;
        using SocketTCP     = Socket<address_family, Protocol::TCP, socket_type>;

        using Prototype::Prototype;

        SocketAddress socket_address;
        Buffer        received_data;

        Socket() : received_data(MAX_BUFFER_SIZE) {}
        Socket(Handle);
        Socket(Handle handle, SocketAddress socket_address) : Socket(handle) { this->socket_address = socket_address; }

        ~Socket() { this->socket_address = {}; }

        Socket(Socket&&)           noexcept;
        void operator = (Socket&&) noexcept;

        Result bind(SocketAddress);
        Result bind(Address address, Port port) { return this->bind(SocketAddress(address, port)); }

        Result listen(int max_connections = SOMAXCONN);

        Result connect(SocketAddress, Poll::Timeout = 1000);
        Result connect(Address address, Port port, Poll::Timeout timeout = 1000) { return this->connect(SocketAddress(address, port), timeout); }

        struct AcceptReturnValue {
            Result    result = Error::Success;
            SocketTCP socket = InvalidHandle;
        };

        AcceptReturnValue accept(Poll::Timeout = 1000);

        struct ReceiveReturnValue {
            Result result = Error::Success;
            Size   value  = 0;
        };

        ReceiveReturnValue receive(Size read_size, Poll::Timeout = 500);

        struct SendReturnValue {
            Result result = Error::Success;
            Size   value  = 0;
        };

        SendReturnValue send(const Buffer&, Poll::Timeout = 500);
        SendReturnValue send(Size size, const void* p_data, Poll::Timeout timeout = 500) { return this->send(Buffer(size, p_data), timeout); }
    };

    template<AddressFamily address_family, SocketType socket_type>
    struct Socket<address_family, Protocol::UDP, socket_type> : public Prototype<address_family, Protocol::UDP, socket_type> {
        using Prototype     = Prototype<address_family, Protocol::UDP, socket_type>;
        using SocketAddress = SocketAddress<address_family>;
        using Address       = Address<address_family>;
        using SocketUDP     = Socket<address_family, Protocol::UDP, socket_type>;

        using Prototype::Prototype;

        Buffer received_data;

        Socket() : received_data(MAX_BUFFER_SIZE) {}
        Socket(Handle);

        struct SendToReturnValue {
            Result result = Error::Success;
            Size   value  = 0;
        };

        Result bind(SocketAddress);
        Result bind(Address address, Port port) { return this->bind(SocketAddress(address, port)); }

        SendToReturnValue send_to(const Buffer&, SocketAddress, Poll::Timeout = 500);

        SendToReturnValue send_to(Size size, const void* p_data, SocketAddress socket_address, Poll::Timeout timeout = 500) { return this->send_to(Buffer(size, p_data), socket_address,               timeout); }
        SendToReturnValue send_to(const Buffer& buffer, Address address, Port port, Poll::Timeout timeout = 500)           { return this->send_to(buffer,               SocketAddress(address, port), timeout); }
        SendToReturnValue send_to(Size size, const void* p_data, Address address, Port port, Poll::Timeout timeout = 500)   { return this->send_to(Buffer(size, p_data), SocketAddress(address, port), timeout); }

        struct ReceiveFromReturnValue {
            Result        result         = Error::Success;
            Size          value          = 0;
            SocketAddress socket_address = {};
        };

        ReceiveFromReturnValue receive_from(Size size, Poll::Timeout = 500);
    };

    using SocketTCP = Socket<AddressFamily::IPv4, Protocol::TCP, SocketType::Stream>;
    using SocketUDP = Socket<AddressFamily::IPv4, Protocol::UDP, SocketType::Datagram>;
};

#include "socket_type/prototype.hpp"
#include "socket_type/tcp.hpp"
#include "socket_type/udp.hpp"