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

Socket::HostAddress Socket::SocketAddress<Socket::AddressFamily::IPv4>::get_address() {
    return HostAddress {
        .address = inet_ntoa(this->sin_addr),
        .port    = ntohs(this->sin_port)
    };
}