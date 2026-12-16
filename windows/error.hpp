struct Socket::Error {
    enum Type : Size {
        Timeout                             = 16001,

        Success                             = 0,
        GenericError                        = SOCKET_ERROR,
        InvalidEventObject                  = WSA_INVALID_HANDLE,
        NotEnoughMemory                     = WSA_NOT_ENOUGH_MEMORY,
        InvalidParameter                    = WSA_INVALID_PARAMETER,
        OperationAborted                    = WSA_OPERATION_ABORTED,
        IO_Incomplete                       = WSA_IO_INCOMPLETE,
        IO_Pending                          = WSA_IO_PENDING,
        InterruptedFunctionCall             = WSAEINTR,
        InvalidHandle                       = WSAEBADF,
        AccessHandle                        = WSAEACCES,
        InvalidPointer                      = WSAEFAULT,
        InvalidArgument                     = WSAEINVAL,
        TooManySockets                      = WSAEMFILE,
        UnavailableResource                 = WSAEWOULDBLOCK,
        OperationNowInProgress              = WSAEINPROGRESS,
        OperationAlreadyInProgress          = WSAEALREADY,
        NotSocket                           = WSAENOTSOCK,
        DestAddressRequired                 = WSAEDESTADDRREQ,
        DatagramSizeInequality              = WSAEMSGSIZE,
        MismatchedProtocol                  = WSAEPROTOTYPE,
        InvalidProtocol                     = WSAENOPROTOOPT,
        UnsupportedProtocol                 = WSAESOCKTNOSUPPORT,
        UnsupportedOperation                = WSAEPFNOSUPPORT,
        UnsupportedAddressFamily            = WSAEAFNOSUPPORT,
        AddressInUse                        = WSAEADDRINUSE,
        AddressDenied                       = WSAEADDRNOTAVAIL,
        DeadNetwork                         = WSAENETDOWN,
        UnreachableNetwork                  = WSAENETUNREACH,
        NetworkDroppedConnection            = WSAENETRESET,
        SoftwareDroppedConnection           = WSAECONNABORTED,
        PeerDroppedConnection               = WSAECONNRESET,
        NotEnoughBufferSpace                = WSAENOBUFS,
        SocketIsConnected                   = WSAEISCONN,
        SocketIsNotConnected                = WSAENOTCONN,
        SocketShutdown                      = WSAESHUTDOWN,
        TooManyReferences                   = WSAETOOMANYREFS,
        TimedOutConnection                  = WSAETIMEDOUT,
        ConnectionRefused                   = WSAECONNREFUSED,
        UntranslatableName                  = WSAELOOP,
        TooLongName                         = WSAENAMETOOLONG,
        DeadHost                            = WSAEHOSTDOWN,
        UnreachableHost                     = WSAEHOSTUNREACH,
        NonEmptyDirectory                   = WSAENOTEMPTY,
        TooManyProcesses                    = WSAEPROCLIM,
        ExceededUserQuota                   = WSAEUSERS,
        ExceededDiskQuota                   = WSAEDQUOT,
        UnavailableHandle                   = WSAESTALE,
        RemoteItem                          = WSAEREMOTE,
        UnavailableNetworkSubsystem         = WSASYSNOTREADY,
        UnsupportedVersion                  = WSAVERNOTSUPPORTED,
        Uninitialized                       = WSANOTINITIALISED,
        ShutdownInProgress                  = WSAEDISCON,
        NoMoreResults                       = WSAENOMORE,
        CanceledCall                        = WSAECANCELLED,
        InvalidProcedureTable               = WSAEINVALIDPROCTABLE,
        InvalidServiceProvider              = WSAEINVALIDPROVIDER,
        FailedServiceProviderInitialization = WSAEPROVIDERFAILEDINIT,
        FailedSyscall                       = WSASYSCALLFAILURE,
        ServiceNotFound                     = WSASERVICE_NOT_FOUND,
        RefusedDatabaseQuery                = WSAEREFUSED,
        NonFoundHost                        = WSAHOST_NOT_FOUND
    };
};

template<>
constexpr std::string_view ResultType<Socket::Error::Type, Socket::Error::Success, Socket::Size>::get_name() const {
    switch (static_cast<Socket::Error::Type>(this->get_value())) {
        case Socket::Error::Timeout:                             return "Timeout";

        case Socket::Error::Success:                             return "Success";
        case Socket::Error::GenericError:                        return "GenericError";
        case Socket::Error::InvalidEventObject:                  return "InvalidEventObject";
        case Socket::Error::NotEnoughMemory:                     return "NotEnoughMemory";
        case Socket::Error::InvalidParameter:                    return "InvalidParameter";
        case Socket::Error::OperationAborted:                    return "OperationAborted";
        case Socket::Error::IO_Incomplete:                       return "IO_Incomplete";
        case Socket::Error::IO_Pending:                          return "IO_Pending";
        case Socket::Error::InterruptedFunctionCall:             return "InterruptedFunctionCall";
        case Socket::Error::InvalidHandle:                       return "InvalidHandle";
        case Socket::Error::AccessHandle:                        return "AccessHandle";
        case Socket::Error::InvalidPointer:                      return "InvalidPointer";
        case Socket::Error::InvalidArgument:                     return "InvalidArgument";
        case Socket::Error::TooManySockets:                      return "TooManySockets";
        case Socket::Error::UnavailableResource:                 return "UnavailableResource";
        case Socket::Error::OperationNowInProgress:              return "OperationNowInProgress";
        case Socket::Error::OperationAlreadyInProgress:          return "OperationAlreadyInProgress";
        case Socket::Error::NotSocket:                           return "NotSocket";
        case Socket::Error::DestAddressRequired:                 return "DestAddressRequired";
        case Socket::Error::DatagramSizeInequality:              return "DatagramSizeInequaility";
        case Socket::Error::MismatchedProtocol:                  return "MismatchedProtocol";
        case Socket::Error::InvalidProtocol:                     return "InvalidProtocol";
        case Socket::Error::UnsupportedProtocol:                 return "UnsupportedProtocol";
        case Socket::Error::UnsupportedOperation:                return "UnsupportedOperation";
        case Socket::Error::UnsupportedAddressFamily:            return "UnsupportedAddressFamily";
        case Socket::Error::AddressInUse:                        return "AddressInUse";
        case Socket::Error::AddressDenied:                       return "AddressDenied";
        case Socket::Error::DeadNetwork:                         return "DeadNetwork";
        case Socket::Error::UnreachableNetwork:                  return "UnreachableNetwork";
        case Socket::Error::NetworkDroppedConnection:            return "NetworkDroppedConnection";
        case Socket::Error::SoftwareDroppedConnection:           return "SoftwareDroppedConnection";
        case Socket::Error::PeerDroppedConnection:               return "PeerDroppedConnection";
        case Socket::Error::NotEnoughBufferSpace:                return "NotEnoughBufferSpace";
        case Socket::Error::SocketIsConnected:                   return "SocketIsConnected";
        case Socket::Error::SocketIsNotConnected:                return "SocketIsNotConnected";
        case Socket::Error::SocketShutdown:                      return "SocketShutdowned";
        case Socket::Error::TooManyReferences:                   return "TooManyReferences";
        case Socket::Error::TimedOutConnection:                  return "TimedOutConnection";
        case Socket::Error::ConnectionRefused:                   return "ConnectionRefused";
        case Socket::Error::UntranslatableName:                  return "UntranslatableName";
        case Socket::Error::TooLongName:                         return "TooLongName";
        case Socket::Error::DeadHost:                            return "DeadHost";
        case Socket::Error::UnreachableHost:                     return "UnreachableHost";
        case Socket::Error::NonEmptyDirectory:                   return "NonEmptyDirectory";
        case Socket::Error::TooManyProcesses:                    return "TooManyProcesses";
        case Socket::Error::ExceededUserQuota:                   return "ExceededUserQuota";
        case Socket::Error::ExceededDiskQuota:                   return "ExceededDiskQuota";
        case Socket::Error::UnavailableHandle:                   return "UnavailableHandle";
        case Socket::Error::RemoteItem:                          return "RemoteItem";
        case Socket::Error::UnavailableNetworkSubsystem:         return "UnavailableNetworkSubsystem";
        case Socket::Error::UnsupportedVersion:                  return "UnsupportedVersion";
        case Socket::Error::Uninitialized:                       return "Uninitialized";
        case Socket::Error::ShutdownInProgress:                  return "ShutdownInProgress";
        case Socket::Error::NoMoreResults:                       return "NoMoreResults";
        case Socket::Error::CanceledCall:                        return "CanceledCall";
        case Socket::Error::InvalidProcedureTable:               return "InvalidProcedureTable";
        case Socket::Error::InvalidServiceProvider:              return "InvalidServiceProvider";
        case Socket::Error::FailedServiceProviderInitialization: return "FailedServiceProviderInitialization";
        case Socket::Error::FailedSyscall:                       return "FailedSyscall";
        case Socket::Error::ServiceNotFound:                     return "ServiceNotFound";
        case Socket::Error::RefusedDatabaseQuery:                return "RefusedDatabaseQuery";
        case Socket::Error::NonFoundHost:                        return "NonFoundHost";
    }

    return "ERROR";
}