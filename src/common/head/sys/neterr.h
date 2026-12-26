/*
 * neterr.h: the errors of the network. The numbers are not those of BSD, as System III has 35 to 38 for others.
 */

#ifndef	EWOULDBLOCK

#define	EWOULDBLOCK	40		/* Operation would block */
#define	EINPROGRESS	41		/* Operation now in progress */
#define	EALREADY	42		/* Operation already in progress */
#define	ENOTSOCK	43		/* Socket operation on non-socket */
#define	EDESTADDRREQ	44		/* Destination address required */
#define	EMSGSIZE	45		/* Message too long */
#define	EPROTOTYPE	46		/* Protocol wrong type for socket */
#define	ENOPROTOOPT	47		/* Protocol not available */
#define	EPROTONOSUPPORT	48		/* Protocol not supported */
#define	ESOCKTNOSUPPORT	49		/* Socket type not supported */
#define	EOPNOTSUPP	50		/* Operation not supported on socket */
#define	EPFNOSUPPORT	51		/* Protocol family not supported */
#define	EAFNOSUPPORT	52		/* Address family not supported by protocol family */
#define	EADDRINUSE	53		/* Address already in use */
#define	EADDRNOTAVAIL	54		/* Can't assign requested address */
#define	ENETDOWN	55		/* Network is down */
#define	ENETUNREACH	56		/* Network is unreachable */
#define	ENETRESET	57		/* Network dropped connection on reset */
#define	ECONNABORTED	58		/* Software caused connection abort */
#define	ECONNRESET	59		/* Connection reset by peer */
#define	ENOBUFS		60		/* No buffer space available */
#define	EISCONN		61		/* Socket is already connected */
#define	ENOTCONN	62		/* Socket is not connected */
#define	ESHUTDOWN	63		/* Can't send after socket shutdown */
#define	ETOOMANYREFS	64		/* Too many references: can't splice */
#define	ETIMEDOUT	65		/* Connection timed out */
#define	ECONNREFUSED	66		/* Connection refused */
#define	EHOSTDOWN	67		/* Host is down */
#define	EHOSTUNREACH	68		/* No route to host */

#endif
