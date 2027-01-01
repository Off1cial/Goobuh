#ifndef PUBLIC_CLIENT_INTERFACE_H
#define PUBLIC_CLIENT_INTERFACE_H

class INetChannel;

class IClient
{
public:
    virtual ~IClient() {}

    virtual void Connect( const char* pName, INetChannel *pChannel ) = 0;
    virtual void Reconnect( void ) = 0;
    virtual void Disconnect( const char* reason, ... );


    virtual int GetClientSlot( void ) = 0;
    virtual const char *GetClientName( void ) = 0;
    virtual INetChannel *GetNetChannel( void ) = 0;
};

#endif