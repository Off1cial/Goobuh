#include "client.h"

IInputSystem *g_InputSystem = NULL;

void CBaseClient::IN_ActivateMouse( void )
{
    g_InputSystem->ActivateMouse();
}

void CBaseClient::IN_DeactivateMouse( void )
{
    g_InputSystem->DeactivateMouse();
}
