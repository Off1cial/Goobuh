#ifndef SERVER_H
#define SERVER_H

#include "core/utlvector.h"
#include "public/iserver.h"

class CBaseServer : public IServer
{
public: // IServer implementation
     
    virtual ~CBaseServer( void );
    
    virtual int GetNumClients( void );
    virtual int GetNumFakeClients( void );
    virtual int GetMaxClients( void );
    virtual IClient *GetClient( int index );
    virtual void DisconnectClient( IClient* client, const char *reason);

    virtual int GetTicks( void );
    virtual float GetTime( void );

    virtual const char *GetServerName( void );
    virtual const char *GetMapName( void );

    virtual int GetUDPPort( void );
    

protected:
    void ProcessConnectionlessPacket( void* packet ); 
    
protected:
    CUtlVector<IClient> m_clients; 
};

#endif
