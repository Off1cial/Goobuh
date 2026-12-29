#include "client.h"


void CBaseClient::IN_ActivateMouse( void )
{
    g_InputSystem->ActivateMouse();
}

void CBaseClient::IN_DeactivateMouse( void )
{
    g_InputSystem->DeactivateMouse();
}


bool CBaseClient::IN_KeyEvent( int eventCode, KeyCode_t keyCode, const char* pBinding )
{
    // Perform whatever the key is bound to?
    if (keyCode == SDL_SCANCODE_0){
        g_InputSystem->ActivateMouse();
    }
    if (keyCode == SDL_SCANCODE_9){
        g_InputSystem->DeactivateMouse();
    }
    return true;
}
