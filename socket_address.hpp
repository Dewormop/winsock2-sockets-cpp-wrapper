#ifdef _WIN64
    #include <winsock2.h>
    #include <ws2ipdef.h>
#endif

#ifdef __linux__
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

#include <string_view>
#include <string>
#include <bit>
#include <cinttypes>

namespace Socket {
    using Port = unsigned short;
    using u32  = uint32_t;

    enum class AddressFamily {
        IPv4 = AF_INET
    };

    template<AddressFamily>
    struct Address {};

    template<>
    struct Address<AddressFamily::IPv4> : public in_addr {
        constexpr Address() : in_addr{}, is_host(false) {}
        constexpr Address(unsigned long address) : is_host(false) { *std::bit_cast<u32*>(this) = address; }

        Address(const char*      address) : is_host(true) { *std::bit_cast<u32*>(this) = inet_addr(address); }
        Address(std::string_view address) : is_host(true) { *std::bit_cast<u32*>(this) = inet_addr(address.data()); }

        std::string get_address() { return inet_ntoa(*this); }

        bool is_host;
    };

    template<AddressFamily>
    struct SocketAddress {};

    template<>
    struct SocketAddress<AddressFamily::IPv4> : public sockaddr_in {
        constexpr SocketAddress();
        SocketAddress(Address<AddressFamily::IPv4>, Port port);

        std::string get_address();
        Port        get_port();
    };
};

constexpr Socket::SocketAddress<Socket::AddressFamily::IPv4>::SocketAddress() {
    this->sin_family = AF_INET;
    this->sin_addr   = {};
    this->sin_port   = {};
}

Socket::SocketAddress<Socket::AddressFamily::IPv4>::SocketAddress(Address<AddressFamily::IPv4> address, Port port) {
    this->sin_family = AF_INET;
    this->sin_addr   = address;
    this->sin_port   = address.is_host ? htons(port) : port;
}

std::string Socket::SocketAddress<Socket::AddressFamily::IPv4>::get_address() {
    return inet_ntoa(this->sin_addr);
}

Socket::Port Socket::SocketAddress<Socket::AddressFamily::IPv4>::get_port() {
    return ntohs(this->sin_port);
}