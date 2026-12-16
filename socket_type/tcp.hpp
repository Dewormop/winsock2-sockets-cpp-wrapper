template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::Socket(Socket&& socket) noexcept : Prototype(std::move(socket)) {
    this->socket_address = socket.socket_address;
    this->received_data = std::move(socket.received_data);

    socket.socket_address = {};
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
void Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::operator = (Socket&& socket) noexcept {
    this->socket_address = socket.socket_address;
    this->received_data = std::move(socket.received_data);

    socket.socket_address = {};

    dynamic_cast<Prototype*>(this)->operator = (std::move(socket));
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::Socket(Handle handle) : Prototype(handle) {
    if (handle == InvalidHandle) return;

    this->received_data.allocate(MAX_BUFFER_SIZE);
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Result Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::bind(SocketAddress socket_address) {
    this->socket_address = socket_address;

    Result result = ::Socket::bind(this->handle, this->socket_address);

    if (result.is_invalid()) {
        auto [address, port] = this->socket_address.get_address();
        logger.warning("SOCKET TCP : FAILED TO BIND SOCKET", "ERROR: {} | ADDRESS: {}:{}", result.get_name(), address, port);
    }

    return result;
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Result Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::listen(int max_connections) {
    Result result = ::Socket::listen(this->handle, max_connections);

    if (result.is_invalid()) logger.warning("SOCKET TCP : FAILED TO LISTEN ON SOCKET", "ERROR: {}", result.get_name());

    return result;
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Result Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::connect(SocketAddress socket_address, Poll::Timeout timeout) {
    this->socket_address = socket_address;

    Result result = ::Socket::connect(this->handle, this->socket_address);

    if      (result.is_valid()) return Error::Success;
    else if (result.is_invalid() && result != Error::UnavailableResource && result != Error::IO_Pending) {
        auto [address, port] = this->socket_address.get_address();
        logger.warning("SOCKET TCP : FAILED TO CONNECT", "ERROR: {} | TO ADDRESS: {}:{}", result.get_name(), address, port);
        return result;
    }

    auto [poll_result, _] = this->poll_event(Poll::Event::Write, timeout);

    return poll_result;
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::AcceptReturnValue Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::accept(Poll::Timeout timeout) {
    auto [poll_result, _] = this->poll_event(Poll::Event::Read, timeout);

    if (poll_result.is_invalid()) return { poll_result, InvalidHandle };

    auto [result, handle, socket_address] = ::Socket::accept<address_family>(this->handle);

    if (result.is_invalid()) {
        logger.warning("SOCKET TCP : FAILED TO ACCEPT SOCKET", "ERROR: {}", result.get_name());

        return { result, InvalidHandle };
    }

    return { Error::Success, std::move(SocketTCP(handle, socket_address)) };
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::ReceiveReturnValue Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::receive(Size read_size, Poll::Timeout timeout) {
    OptionalResult result = ::Socket::receive(this->handle, this->received_data.p_data, this->received_data.size, 0);

    Size received_size = 0;

    while (true) {
        if (result.is_invalid()) {
            if (result.get_result() != Error::UnavailableResource) {
                logger.warning("SOCKET TCP : FAILED TO RECEIVE DATA", "ERROR: {}", result.get_result().get_name());
                return { result.get_result(), received_size };
            }

            auto [poll_result, _] = this->poll_event(Poll::Event::Write, timeout);

            if (poll_result.is_invalid()) return { poll_result, received_size };

        } else if (result.get_value() > 0) {
            received_size += result.get_value();

            if (received_size >= this->received_data.size || received_size >= read_size) break;

        } else {
            logger.info("SOCKET TCP : CONNECTION DROPPED BY PEER", "");
            return { Error::PeerDroppedConnection, received_size };
        }

        result = ::Socket::receive(this->handle, this->received_data.get_data() + received_size, this->received_data.size - received_size, 0);
    }

    return { Error::Success, received_size };
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::SendReturnValue Socket::Socket<address_family, Socket::Protocol::TCP, socket_type>::send(const Buffer& buffer, Poll::Timeout timeout) {
    OptionalResult result = ::Socket::send(this->handle, buffer.p_data, buffer.size, 0);

    Size sended_size = 0;

    if (result.is_invalid() && result.get_result() != Error::UnavailableResource) {
        logger.warning("SOCKET TCP : FAILED TO SEND", "ERROR: {}", result.get_result().get_name());
        return { result.get_result(), 0 };
    }

    while (true) {
        if (result.is_invalid()) {
            if (result.get_result() != Error::UnavailableResource) {
                logger.warning("SOCKET TCP : FAILED TO SEND", "ERROR: {}", result.get_result().get_name());
                return { result.get_result(), sended_size };
            }

            auto [poll_result, _] = this->poll_event(Poll::Event::Read, timeout);

            if (poll_result.is_invalid()) return { poll_result, sended_size };

        } else if (result.get_value() > 0) {
            sended_size += result.get_value();

            if (sended_size >= buffer.size) break;

        } else {
            logger.info("SOCKET TCP : CONNECTION DROPPED BY PEER", "");
            return { Error::PeerDroppedConnection, sended_size };
        }

        result = ::Socket::send(this->handle, buffer.p_data, buffer.size, 0);
    }

    return { Error::Success, sended_size };
}