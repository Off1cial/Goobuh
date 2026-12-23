#ifndef PUBLIC_CLIENT_LIB_H
#define PUBLIC_CLIENT_LIB_H

// A purely abstract class
class IClientLib
{
public:
    virtual int Init() = 0;
    virtual void Shutdown( void ) = 0;
};




#endif