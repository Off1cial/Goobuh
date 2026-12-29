#ifndef CL_LIB_H
#define CL_LIB_H

#include "shared/interface.h"
#include "public/clientlib.h"
#include "public/inputsystem/inputsystem.h"

extern IInputSystem* g_InputSystem;

class CBaseClient : public IClientLib
{
public:
    // cl_main.c
    int Init( CreateInterfaceFn engineFactory ) override;
    void Shutdown() override;


    // cl_input.c
    void IN_ActivateMouse( void ) override;
    void IN_DeactivateMouse( void ) override;
    bool IN_KeyEvent( int eventCode, KeyCode_t keyCode, const char* pBinding ) override;
private:
};



#endif
