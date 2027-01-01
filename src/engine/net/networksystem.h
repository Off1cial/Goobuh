#ifndef NETWORK_SYSTEM_H
#define NETWORK_SYSTEM_H

#include <stdint.h>

#include "public/inetchannel.h"
#include "net/net.h"

class CNetServer;
class CNetClient;



// As one computer can run a server and a client, we need a way to manage both
class CNetworkSystem // : public INetworkSystem - not implemented
{
public:
    CNetworkSystem();
    ~CNetworkSystem();
    
    // Server functionality
    bool StartServer( uint16_t listenPort );
    bool ShutdownServer( void );

    // Client functionality
    bool StartClient( uint16_t listenPort );
    bool ShutdownClient( void );
    INetChannel* ConnectClientToServer( const char* ip, uint16_t serverPort );
    void DisconnectClientFromServer( INetChannel* pChan );
    
    // General
    float GetTime() const;

    // Additional
    const char* GetLocalHostName( void ) const;
    const netaddr_t GetLocalHostAddress( void ) const;

private:
    CNetClient* m_pNetClient;
    CNetServer* m_pNetServer;

    netaddr_t m_localAddress;
};

extern CNetworkSystem* g_NetworkSystem;

#endif
