#ifndef PUBLIC_CLIENT_LIB_H
#define PUBLIC_CLIENT_LIB_H

#include "inputsystem/input.h"

// Forward declaration
class ConVar;

class IInputSystem;
// A purely abstract class
class IClientLib
{
public:
    virtual int Init( CreateInterfaceFn engineFactory ) = 0;
    virtual void Shutdown( void ) = 0;

    virtual void IN_ActivateMouse( void ) = 0;
    virtual void IN_DeactivateMouse( void ) = 0;
    virtual bool IN_KeyEvent( int eventCode, KeyCode_t keyCode, const char* pBinding ) = 0;
};




#endif