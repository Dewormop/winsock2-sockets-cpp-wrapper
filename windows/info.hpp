Socket::WSA_Library::WSA_Library() {
    if (WSAStartup(MAKEWORD(2, 2), &this->wsa_data) != NO_ERROR)
        logger.warning("WSA LIBRARY : FAILED TO LOAD", "ERROR: {}", Result(WSAGetLastError()).get_name());
}

Socket::WSA_Library::~WSA_Library() {
    if (WSACleanup() != NO_ERROR)
        logger.warning("WSA_LIBRARY : FAILED TO CLOSE", "ERROR: {}", Result(WSAGetLastError()).get_name());
}