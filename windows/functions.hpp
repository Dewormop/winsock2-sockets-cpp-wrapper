template<Socket::AddressFamily address_family, Socket::Protocol protocol, Socket::SocketType socket_type>
Socket::CreateReturnValue Socket::create() {
    CreateReturnValue output {};

    output.handle = ::socket(static_cast<int>(address_family), static_cast<int>(socket_type), static_cast<int>(protocol));

    if (output.handle == InvalidHandle) output.result = WSAGetLastError();

    return output;
}

Socket::Result Socket::destroy(Handle handle) {
    int value = ::closesocket(handle);

    if (value == Error::GenericError) return WSAGetLastError();
    else                              return Error::Success;
}

Socket::OptionalResult Socket::poll(std::vector<Poll>& poll_info, Poll::Timeout timeout) {
    int value = ::WSAPoll(reinterpret_cast<pollfd*>(poll_info.data()), poll_info.size(), timeout);

    if      (value == 0)                   return Result(Socket::Error::Timeout);
    else if (value == Error::GenericError) return Result(WSAGetLastError());
    else                                   return value;
}

Socket::OptionalResult Socket::poll(Socket::Poll& poll_info, Socket::Poll::Timeout timeout) {
    int value = ::WSAPoll(reinterpret_cast<pollfd*>(&poll_info), 1, timeout);

    if      (value == 0)                   return Result(Socket::Error::Timeout);
    else if (value == Error::GenericError) return Result(WSAGetLastError());
    else                                   return value;
}

Socket::Result Socket::set_io_mode(Handle handle, i32 mode, u32 option) {
    int value = ::ioctlsocket(handle, mode, reinterpret_cast<unsigned long*>(&option));

    if (value == Error::GenericError) return WSAGetLastError();
    else                              return Error::Success;
}

template<>
struct Socket::Option::Value<Socket::Option::Error> { Result result; };
template<>
struct Socket::Option::Value<Socket::Option::UnicastInterface> { DWORD interface_index; };

template<Socket::Option::Type type>
Socket::GetOptionReturnValue<type> Socket::get_option(Handle handle, Level level) {
    GetOptionReturnValue<type> output {};

    output.value_length = sizeof(output.value);
    output.result = ::getsockopt(handle, static_cast<int>(level), static_cast<int>(type), reinterpret_cast<char*>(&output.value), &output.value_length);

    if (output.result == Error::GenericError) output.result = WSAGetLastError();

    return output;
}

template<Socket::Option::Type type>
Socket::Result Socket::set_option(Handle handle, Level level, Option::Value<type> option) {
    Result result = setsockopt(handle, static_cast<int>(level), static_cast<int>(type), reinterpret_cast<const char*>(&option), sizeof(option));

    if (result == Error::GenericError) result = WSAGetLastError();

    return result;
}

Socket::OptionalResult Socket::receive(Handle handle, void* p_data, Size size, int flags) {
    Size value = ::recv(handle, reinterpret_cast<char*>(p_data), size, flags);

    if (value == Error::GenericError) return Result(WSAGetLastError());
    else                              return value;
}

Socket::OptionalResult Socket::send(Handle handle, const void* p_data, Size size, int flags) {
    Size value = ::send(handle, reinterpret_cast<const char*>(p_data), size, flags);

    if (value == Error::GenericError) return Result(WSAGetLastError());
    else                              return value;
}

template<Socket::AddressFamily address_family>
Socket::Result Socket::connect(Socket::Handle handle, SocketAddress<address_family> socket_address) {
    int value = ::connect(handle, reinterpret_cast<sockaddr*>(&socket_address), static_cast<SocketLength>(sizeof(socket_address)));

    if (value == Error::GenericError) return WSAGetLastError();
    else                              return Error::Success;
}

template<Socket::AddressFamily address_family>
Socket::AcceptReturnValue<address_family> Socket::accept(Handle handle) {
    AcceptReturnValue<address_family> output {};

    SocketLength size = sizeof(output.address);

    output.handle = ::accept(handle, reinterpret_cast<sockaddr*>(&output.address), &size);

    if (output.handle == InvalidHandle) output.result = WSAGetLastError();

    return output;
}

template<Socket::AddressFamily address_family>
Socket::Result Socket::bind(Handle handle, SocketAddress<address_family> socket_address) {
    int value = ::bind(handle, reinterpret_cast<sockaddr*>(&socket_address), static_cast<SocketLength>(sizeof(socket_address)));

    if (value == Error::GenericError) return WSAGetLastError();
    else                              return Error::Success;
}

Socket::Result Socket::listen(Handle handle, int max_connections) {
    int value = ::listen(handle, max_connections);

    if (value == Socket::Error::GenericError) return WSAGetLastError();
    else                                      return Error::Success;
}

template<Socket::AddressFamily address_family>
Socket::ReceiveFromReturnValue<address_family> Socket::receive_from(Handle handle, void *p_data, Size size, int flags) {
    Socket::ReceiveFromReturnValue<address_family> output {};

    SocketLength address_size = sizeof(output.address);

    Size value = ::recvfrom(handle, reinterpret_cast<char*>(p_data), size, flags, reinterpret_cast<sockaddr*>(&output.address), &address_size);

    if (value == Error::GenericError) output.result = Result(WSAGetLastError());
    else                              output.result = value;

    return output;
}

template<Socket::AddressFamily address_family>
Socket::OptionalResult Socket::send_to(Handle handle, const void* p_data, Size size, int flags, SocketAddress<address_family> socket_address) {
    Size value = ::sendto(handle, reinterpret_cast<const char*>(p_data), size, flags, reinterpret_cast<sockaddr*>(&socket_address), static_cast<SocketLength>(sizeof(socket_address)));

    if (value == Error::GenericError) return Result(WSAGetLastError());
    else                              return value;
}

template<Socket::AddressFamily address_family>
Socket::OptionalResult Socket::send_to(Handle handle, const void* p_data, Size size, int flags, Address<address_family> address, Port port) {
    return send_to(handle, p_data, size, flags, SocketAddress<address_family>(address, port));
}