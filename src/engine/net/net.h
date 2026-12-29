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
    #include <arpa/inet.h>
    #include <netinet/in.h>   /* sockaddr_in */
    #include <netdb.h>        /* getaddrinfo */
    #include <sys/socket.h>
    #include <unistd.h>
#endif

#include "shared/defs.h"

// Net socket types
enum 
{
    NS_CLIENT = 0,
    NS_SERVER,
};

typedef struct netaddr_t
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
} netaddr_t;

bool NET_Init( void );
void NET_Shutdown( void );

const char* NET_AddrToString( netaddr_t addr );
netaddr_t NET_AddrFromString( const char* addr, uint16_t port );

extern netaddr_t net_local_addr;

#endif
