#ifndef PUBLIC_SERVER_INTERFACE_H
#define PUBLIC_SERVER_INTERFACE_H

class IClient;

class ConVar;

class IServer
{
public:

    virtual ~IServer() {}

    virtual int         GetNumClients( void ) = 0;
    virtual int         GetNumFakeClients( void ) = 0;
    virtual int         GetMaxClients( void ) = 0;
    virtual IClient     *GetClient( int index ) = 0;
    virtual void        DisconnectClient( IClient* client, const char* reason ) = 0;

    virtual int         GetTicks( void ) = 0;
    virtual float       GetTime( void ) = 0;

    virtual const char *GetServerName( void ) = 0;
    virtual const char *GetMapName( void ) = 0;

    virtual int         GetUDPPort( void ) = 0;
};

#endif