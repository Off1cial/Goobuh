#include <stdlib.h>

#include "core/dbg.h"
#include "shared/interface.h"

#include "public/inputsystem/input.h"
#include "public/inputsystem/inputsystem.h"
#include "public/enginelib.h"

#include "enginelib.h"



EXPOSE_INTERFACE( CEngine, IEngineLib, "EngineVersion0" );

IInputSystem* g_InputSystem = NULL;

int CEngine::Init( void )
{ 
    Msg("CEngine::Init()\n");
    m_bRunning = true;

    SDL_Init(SDL_INIT_VIDEO);

    int code = 0;
    g_InputSystem = (IInputSystem*)CreateInterfaceInternal(INPUTSYSTEM_INTERFACE_NAME, &code);
    if (NULL == g_InputSystem){
        Msg("CEngine::Init(), failed to find internal input interface\n");
        return false;
    }
    Msg("CEngine::Init(): Found input interface: %s\n", INPUTSYSTEM_INTERFACE_NAME);
    return m_bRunning;
}
void CEngine::Shutdown( void ){
    exit(1);
}

void CEngine::Run( void )
{
    while(m_bRunning)
    {
        g_InputSystem->Poll();
        InputEvent_t latest = g_InputSystem->LatestEvent();
        if (latest.type == IE_ButtonPressed){
            Msg("Quit\n");
            exit(1);
        }

    }
}
