#ifndef NET_H
#define NET_H

#include "core/dbg.h"

#ifdef _WIN32
    /* FIX: Define WIN32_LEAN_AND_MEAN to exclude unneeded Windows headers (like Fibers) */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
#define SOCKET_INVALID -1
    #include <arpa/inet.h>
    #include <netinet/in.h>   /* sockaddr_in */
    #include <netdb.h>        /* getaddrinfo */
    #include <sys/socket.h>
    #include <unistd.h>
#endif

#include "shared/defs.h"



#define NET_MAX_PAYLOAD 4000
#define NET_MAX_PACKET 4096

#define NET_MAX_DATAGRAM_PAYLOAD 512
#define NET_MIN_PACKET 16

#define NET_DEFAULT_RATE 10000
#define NET_MAX_RATE (5 * NET_DEFAULT_RATE)
#define NET_MIN_RATE 100

#define NET_SIGNON_TIMEOUT 30.0F

typedef enum
{
    CONNECTION_STATE_DISCONNECTED,
    CONNECTION_STATE_CONNECTED,
} ConnectionState_t;


// Net socket types
typedef enum 
{
    NS_CLIENT = 0,
    NS_SERVER,
} netsocket_t;

typedef int netsockhandle_t;

typedef struct netaddr_s netaddr_t;

struct netaddr_s
{
    uint32_t ip;
    uint16_t port;

    FORCEINLINE uint8_t operator[](int index){
        Assert( 0 <= index && index <= 3);
        return (uint8_t)(ip >> (3 - index));
    }
    FORCEINLINE bool operator== (const netaddr_t& other)
    {
        return (other.ip == ip) && (other.port == port);
    }
    FORCEINLINE bool operator!= (const netaddr_t& other)
    {
        return !((*this)==other);
    }

    FORCEINLINE struct sockaddr_in ToSockAddrIPV4() const {
        return (struct sockaddr_in)
        {.sin_family = AF_INET, 
            .sin_port = htons(port), 
            .sin_addr.s_addr = htonl(ip)};    
    }
};

bool NET_Init( void );
void NET_Shutdown( void );

const char* NET_AddrToString( netaddr_t addr );
netaddr_t NET_AddrFromString( const char* addr, uint16_t port );

extern netaddr_t net_local_addr;

#endif
