template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::Prototype<address_family, protocol, socket_type>::Prototype() {
    auto [result, handle] = ::Socket::create<address_family, protocol, socket_type>();

    if (result.is_invalid()) logger.warning("SOCKET : FAILED TO CREATE", "ERROR: {}", result.get_name());

    this->handle = handle;

    result = ::Socket::set_io_mode(this->handle, FIONBIO, true);

    if (result.is_invalid()) logger.warning("SOCKET : FAILED TO SET SOCKET TO NON-BLOCKING MODE", "ERROR: {}", result.get_name());
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::Prototype<address_family, protocol, socket_type>::Prototype(Handle handle) {
    if (handle == InvalidHandle) return;

    this->handle = handle;

    Result result = ::Socket::set_io_mode(this->handle, FIONBIO, true);

    if (result.is_invalid()) logger.warning("SOCKET : FAILED TO SET SOCKET TO NON-BLOCKING MODE", "ERROR: {}", result.get_name());
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::Prototype<address_family, protocol, socket_type>::~Prototype() {
    if (this->is_valid()) {
        Result result = ::Socket::set_io_mode(this->handle, FIONBIO, false);

        if (result.is_invalid()) logger.warning("SOCKET : FAILED TO SET SOCKET TO BLOCKING MODE", "ERROR: {}", result.get_name());

        result = ::Socket::destroy(this->handle);

        this->handle = InvalidHandle;

        if (result.is_invalid()) logger.warning("SOCKET : FAILED TO DESTROY", "ERROR: {}", result.get_name());
    }
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::Prototype<address_family, protocol, socket_type>::Prototype(Prototype&& socket) noexcept {
    this->~Prototype();

    this->handle  = socket.handle;
    socket.handle = InvalidHandle;
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
void Socket::Prototype<address_family, protocol, socket_type>::operator = (Prototype&& socket) noexcept {
    this->~Prototype();

    this->handle  = socket.handle;
    socket.handle = InvalidHandle;
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::Prototype<address_family, protocol, socket_type>::PollEventReturnValue Socket::Prototype<address_family, protocol, socket_type>::poll_event(Poll::Event::Value event, Poll::Timeout timeout) {
    constexpr bool check_connection_closed = protocol == Protocol::TCP;

    Poll           poll_info(*this, event);
    OptionalResult result = ::Socket::poll(poll_info, timeout);

    if (result.get_result() == Error::Timeout)
        return { Error::Timeout, poll_info };

    if (result.is_invalid()) {
        logger.warning("SOCKET : FAILED TO POLL EVENT", "ERROR: {} | EVENT: {}", result.get_result().get_name(), event);
        return { result.get_result(), poll_info };
    }

    if (poll_info.out_event & event) return { Error::Success, poll_info };

    if constexpr (check_connection_closed) if (poll_info.out_event & Poll::Event::R_ConnectionClosed) {
        logger.info("SOCKET : CONNECTION DROPPED BY PEER", "");
        return { Error::PeerDroppedConnection, poll_info };
    }

    if (poll_info.out_event & Poll::Event::R_InvalidSocket) {
        logger.warning("SOCKET : FUNCTION \"poll\" WAS USED BY INVALID SOCKET", "");
        return { Error::NotSocket, poll_info };
    }

    if (poll_info.out_event & Poll::Event::R_Error) {
        auto option = ::Socket::get_option<Option::Error>(this->handle, Level::Socket);

        if (option.result.is_invalid()) {
            logger.warning("SOCKET : FAILED TO GET ERROR ABOUT SOCKET", "ERROR: {}", option.result.get_name());
            return { option.result, poll_info };
        }

        return { option.value.result, poll_info };
    }

    return {};
}

template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
constexpr Socket::Poll::Poll(Prototype<address_family, protocol, socket_type>& socket, Event::Value in_event) : handle(socket.handle), in_event(in_event) {}