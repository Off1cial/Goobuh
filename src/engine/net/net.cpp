#include <stdio.h>
#include "net.h"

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

static char stringbuff[8][64] = {0};
netaddr_t net_local_addr = {0};

const char* NET_AddrToString( netaddr_t addr )
{
    static int k = 0; 
    char* buff = stringbuff[k++];
    
    struct in_addr ia;
    ia.s_addr = htonl(addr.ip);
    int z = snprintf( buff, 64, "%s:%u", inet_ntoa(ia), addr.port);
    Assert(z <= 64);
    return buff;
}


netaddr_t NET_AddrFromString( const char *addr, uint16_t port )
{
    netaddr_t net{};
    struct in_addr ia;
    inet_aton( addr, &ia );
    net.ip = ntohl(ia.s_addr);
    net.port = port;
    return net;
}


static netaddr_t NET_GetLocalAddress( void )
{
    char buff[64];
    memset(buff, 0, 64);
    if ( gethostname( buff, sizeof(buff)) != 0){
        buff[0] = 0;
    }
    buff[sizeof(buff) - 1] = 0;
    Msg("NET_HostName: %s\n", buff);

    struct sockaddr_in sockaddr;
    socklen_t len = sizeof( sockaddr );

    //int res = getsockname()
#ifndef _DEBUG
#error "implement me!!"
#endif
    return net_local_addr;
}


bool NET_Init()
{
#ifdef _WIN32
    // WinSock shit
#endif
    NET_GetLocalAddress();

    return true;
}

void NET_Shutdown()
{
#ifdef _WIN32

#endif
}



