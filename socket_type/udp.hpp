template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::Socket(Handle handle) : Prototype(handle) {
    if (handle == InvalidHandle) return;

    this->received_data.allocate(MAX_BUFFER_SIZE);
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Result Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::bind(SocketAddress socket_address) {
    Result result = ::Socket::bind(this->handle, socket_address);

    if (result.is_invalid()) {
        auto [address, port] = socket_address.get_address();
        logger.warning("SOCKET TCP : FAILED BIND SOCKET", "ERROR: {} | WITH ADDRESS: {}:{}", result.get_name(), address, port);
    }

    return result;
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::SendToReturnValue Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::send_to(const Buffer& buffer, SocketAddress socket_address, Poll::Timeout timeout) {
    OptionalResult result = ::Socket::send_to(this->handle, buffer.p_data, buffer.size, 0, socket_address);

    if (result.is_valid()) return { Error::Success, static_cast<Size>(result.get_value()) };

    if (result.is_invalid() && result.get_result() != Error::UnavailableResource) {
        auto [address, port] = socket_address.get_address();
        logger.warning("SOCKET UDP : FAILED TO SEND", "ERROR: {} | TO ADDRESS: {}:{}", result.get_result().get_name(), address, port);
        return { result.get_result() };
    }

    auto [poll_result, _] = this->poll_event(Poll::Event::Write, timeout);

    if (poll_result.is_invalid()) return { poll_result };

    result = ::Socket::send_to(this->handle, buffer.p_data, buffer.size, 0, socket_address);

    if (result.is_invalid()) {
        auto [address, port] = socket_address.get_address();
        logger.warning("SOCKET UDP : FAILED TO SEND", "ERROR: {} | TO ADDRESS: {}:{}", result.get_result().get_name(), address, port);
        return { result.get_result() };
    }

    return { Error::Success, static_cast<Size>(result.get_value()) };
}

template<Socket::AddressFamily address_family, Socket::SocketType socket_type>
Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::ReceiveFromReturnValue Socket::Socket<address_family, Socket::Protocol::UDP, socket_type>::receive_from(Size size, Poll::Timeout timeout) {
    auto output = ::Socket::receive_from<address_family>(this->handle, this->received_data.p_data, this->received_data.size, 0);

    if (output.result.is_valid()) return { Error::Success, static_cast<Size>(output.result.get_value()), output.address };

    if (output.result.is_invalid() && output.result.get_result() != Error::UnavailableResource) {
        logger.warning("SOCKET UDP : FAILED TO RECEIVE", "ERROR: {}", output.result.get_result().get_name());
        return { output.result.get_result() };
    }

    auto [poll_result, _] = this->poll_event(Poll::Event::Read, timeout);

    if (poll_result.is_invalid()) return { poll_result };

    output = ::Socket::receive_from<address_family>(this->handle, this->received_data.p_data, this->received_data.size, 0);

    if (output.result.is_invalid()) {
        logger.warning("SOCKET UDP : FAILED TO RECEIVE", "ERROR: {}", output.result.get_result().get_name());
        return { output.result.get_result() };
    }

    return { Error::Success, static_cast<Size>(output.result.get_value()), output.address };
}