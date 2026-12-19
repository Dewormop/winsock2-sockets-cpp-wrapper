struct Socket::Error {
    enum Type : Size {
        Timeout                             = -2,
        Success                             = 0,
        GenericError                        = -1,
        NotEnoughMemory                     = ENOMEM,
        InvalidParameter                    = EINVAL,
        OperationAborted                    = ECANCELED,
        IO_Pending                          = EINPROGRESS,
        InterruptedFunctionCall             = EINTR,
        InvalidHandle                       = EBADF,
        AccessHandle                        = EACCES,
        InvalidPointer                      = EFAULT,
        TooManySockets                      = EMFILE,
        UnavailableResource                 = EAGAIN,
        OperationAlreadyInProgress          = EALREADY,
        NotSocket                           = ENOTSOCK,
        DestAddressRequired                 = EDESTADDRREQ,
        DatagramSizeInequality              = EMSGSIZE,
        MismatchedProtocol                  = EPROTOTYPE,
        InvalidProtocol                     = ENOPROTOOPT,
        UnsupportedProtocol                 = ESOCKTNOSUPPORT,
        UnsupportedOperation                = EPFNOSUPPORT,
        UnsupportedAddressFamily            = EAFNOSUPPORT,
        AddressInUse                        = EADDRINUSE,
        AddressDenied                       = EADDRNOTAVAIL,
        DeadNetwork                         = ENETDOWN,
        UnreachableNetwork                  = ENETUNREACH,
        NetworkDroppedConnection            = ENETRESET,
        SoftwareDroppedConnection           = ECONNABORTED,
        PeerDroppedConnection               = ECONNRESET,
        NotEnoughBufferSpace                = ENOBUFS,
        SocketIsConnected                   = EISCONN,
        SocketIsNotConnected                = ENOTCONN,
        SocketShutdown                      = ESHUTDOWN,
        TooManyReferences                   = ETOOMANYREFS,
        TimedOutConnection                  = ETIMEDOUT,
        ConnectionRefused                   = ECONNREFUSED,
        UntranslatableName                  = ELOOP,
        TooLongName                         = ENAMETOOLONG,
        DeadHost                            = EHOSTDOWN,
        UnreachableHost                     = EHOSTUNREACH,
        NonEmptyDirectory                   = ENOTEMPTY,
        ExceededUserQuota                   = EUSERS,
        ExceededDiskQuota                   = EDQUOT,
        UnavailableHandle                   = ESTALE,
        RemoteItem                          = EREMOTEIO,
        Uninitialized                       = ENOSYS,
        NoMoreResults                       = ENODATA,
        ServiceNotFound                     = ENOENT,
        NonFoundHost                        = HOST_NOT_FOUND
    };
};

template<>
constexpr std::string_view ResultType<Socket::Error::Type, Socket::Error::Success, Socket::Size>::get_name() const {
    switch (static_cast<Socket::Error::Type>(this->get_value())) {
        case Socket::Error::Timeout: return "Timeout";
        case Socket::Error::Success: return "Success";
        case Socket::Error::GenericError: return "GenericError";
        case Socket::Error::NotEnoughMemory: return "NotEnoughMemory";
        case Socket::Error::InvalidParameter: return "InvalidParameter";
        case Socket::Error::OperationAborted: return "OperationAborted";
        case Socket::Error::IO_Pending: return "IO_Pending";
        case Socket::Error::InterruptedFunctionCall: return "InterruptedFunctionCall";
        case Socket::Error::InvalidHandle: return "InvalidHandle";
        case Socket::Error::AccessHandle: return "AccessHandle";
        case Socket::Error::InvalidPointer: return "InvalidPointer";
        case Socket::Error::TooManySockets: return "TooManySockets";
        case Socket::Error::UnavailableResource: return "UnavailableResource";
        case Socket::Error::OperationAlreadyInProgress: return "OperationAlreadyInProgress";
        case Socket::Error::NotSocket: return "NotSocket";
        case Socket::Error::DestAddressRequired: return "DestAddressRequired";
        case Socket::Error::DatagramSizeInequality: return "DatagramSizeInequality";
        case Socket::Error::MismatchedProtocol: return "MismatchedProtocol";
        case Socket::Error::InvalidProtocol: return "InvalidProtocol";
        case Socket::Error::UnsupportedProtocol: return "UnsupportedProtocol";
        case Socket::Error::UnsupportedOperation: return "UnsupportedOperation";
        case Socket::Error::UnsupportedAddressFamily: return "UnsupportedAddressFamily";
        case Socket::Error::AddressInUse: return "AddressInUse";
        case Socket::Error::AddressDenied: return "AddressDenied";
        case Socket::Error::DeadNetwork: return "DeadNetwork";
        case Socket::Error::UnreachableNetwork: return "UnreachableNetwork";
        case Socket::Error::NetworkDroppedConnection: return "NetworkDroppedConnection";
        case Socket::Error::SoftwareDroppedConnection: return "SoftwareDroppedConnection";
        case Socket::Error::PeerDroppedConnection: return "PeerDroppedConnection";
        case Socket::Error::NotEnoughBufferSpace: return "NotEnoughBufferSpace";
        case Socket::Error::SocketIsConnected: return "SocketIsConnected";
        case Socket::Error::SocketIsNotConnected: return "SocketIsNotConnected";
        case Socket::Error::SocketShutdown: return "SocketShutdown";
        case Socket::Error::TooManyReferences: return "TooManyReferences";
        case Socket::Error::TimedOutConnection: return "TimedOutConnection";
        case Socket::Error::ConnectionRefused: return "ConnectionRefused";
        case Socket::Error::UntranslatableName: return "UntranslatableName";
        case Socket::Error::TooLongName: return "TooLongName";
        case Socket::Error::DeadHost: return "DeadHost";
        case Socket::Error::UnreachableHost: return "UnreachableHost";
        case Socket::Error::NonEmptyDirectory: return "NonEmptyDirectory";
        case Socket::Error::ExceededUserQuota: return "ExceededUserQuota";
        case Socket::Error::ExceededDiskQuota: return "ExceededDiskQuota";
        case Socket::Error::UnavailableHandle: return "UnavailableHandle";
        case Socket::Error::RemoteItem: return "RemoteItem";
        case Socket::Error::Uninitialized: return "Uninitialized";
        case Socket::Error::NoMoreResults: return "NoMoreResults";
        case Socket::Error::ServiceNotFound: return "ServiceNotFound";
        case Socket::Error::NonFoundHost: return "NonFoundHost";
    }
}