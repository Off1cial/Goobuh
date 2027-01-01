#ifndef NET_UDP_SOCKET_H
#define NET_UDP_SOCKET_H

#include "shared/types.h"
#include "net/net.h"
#include <cstddef>

class CUDPSocket
{
public:
    ~CUDPSocket();

    bool Init( uint16_t bindPort );
    void Shutdown( void );

    void Clear( void );

    size_t RecvFrom( netaddr_t &from, byte* buff, size_t bufflen );
    bool SendTo( const netaddr_t& recipient, const byte* buff, size_t bufflen );

private:
    bool CreateHandle( void );
    netaddr_t m_addr = {0};
    int m_nHandle = -1;
    int m_sPort = 0; 
};

#endif
