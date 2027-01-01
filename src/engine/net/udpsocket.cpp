#include <stdlib.h>
#include "net/udpsocket.h"
#include "net/net.h"

CUDPSocket::~CUDPSocket()
{
    Shutdown();
}

void CUDPSocket::Shutdown()
{
    close(m_nHandle);
    Clear();
}


void CUDPSocket::Clear()
{
    m_nHandle = SOCKET_INVALID;
    m_sPort = 0;
    m_addr = {0};
}

bool CUDPSocket::Init( uint16_t bindPort )
{


#ifdef _WIN32
// Windows
#else
// Linux
    
    int handle = socket( AF_INET, SOCK_DGRAM, 0) ;
    if ( handle == SOCKET_INVALID ){
        return false;
    }
    
    struct sockaddr_in sockaddr = {0};
    sockaddr.sin_port = htons(bindPort);
    sockaddr.sin_family = AF_INET;
    int res = bind( handle, (struct sockaddr*)&sockaddr, sizeof(sockaddr) );
    if (res == -1){
        return false;
    }

    m_nHandle = handle;
    m_sPort = bindPort;
     

#endif
    return true;
}

size_t CUDPSocket::RecvFrom(netaddr_t &from, byte *buff, size_t bufflen)
{
    Assert(bufflen <= NET_MAX_PAYLOAD);
    struct sockaddr_in fromaddr = {0};
    socklen_t fromlen = sizeof(fromaddr);

    size_t numbytes = recvfrom( m_nHandle, buff, bufflen, 0, (struct sockaddr*)&fromaddr, &fromlen );
    
    // Discard entire transmission if too large for now
    if (numbytes >= bufflen)
        return 0;

    return numbytes;
}

bool CUDPSocket::SendTo( const netaddr_t& recipient, const byte *buff, size_t bufflen )
{
    struct sockaddr_in addr = recipient.ToSockAddrIPV4();

    size_t bytesSent = sendto( 
            m_nHandle, 
            buff, 
            bufflen, 
            0, 
            (struct sockaddr*)&addr, 
            sizeof(addr) );
    
    return bytesSent > 0;
}


