#ifndef PUBLIC_ENGINE_LIB_H
#define PUBLIC_ENGINE_LIB_H

class IEngineLib
{
public:
    virtual int Init( void ) = 0;
    virtual void Shutdown( void ) = 0;

    virtual void Run( void ) = 0;
};


#endif
