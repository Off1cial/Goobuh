#ifndef PUBLIC_INETCHANNEL_INTERFACE_H
#define PUBLIC_INETCHANNEL_INTERFACE_H

typedef struct netaddr_s netaddr_t;

class INetChannel 
{
public:
    virtual netaddr_t GetRemoteAddress( void ) const = 0;

        
};

#endif
