#include <ctime>
#include <stdlib.h>

#include "clientlib.h"
#include "core/dbg.h"
#include "shared/interface.h"

#include "public/inputsystem/input.h"
#include "public/inputsystem/inputsystem.h"
#include "public/enginelib.h"
#include "public/iphysicslib.h"

#include "net/net.h"

#include "enginelib.h"
#include "irenderer.h"


EXPOSE_INTERFACE( CEngine, IEngineLib, "EngineVersion0" );


ConVar cv_max_fps( "max_fps", 300.0f );



int CEngine::Init( void )
{ 
    Msg("CEngine::Init()\n");
    m_bRunning = true;

    SDL_Init(SDL_INIT_VIDEO);

    int code = 0;
    m_pInputSystem = (IInputSystem*)CreateInterfaceInternal(INPUTSYSTEM_INTERFACE_NAME, &code);
    if (NULL == m_pInputSystem){
        Msg("CEngine::Init(), failed to find internal input interface\n");
        return false;
    }
    Msg("CEngine::Init(): Found input interface: %s\n", INPUTSYSTEM_INTERFACE_NAME);


    m_pRenderSystem = (IRenderSystem*)CreateInterfaceInternal(RENDERER_INTERFACE_VERSION, &code);
    if (NULL == m_pRenderSystem){
        Msg("CEngine::Init(): failed to find internal renderer interface\n");
        return false;
    }
    Msg("CEngine::Init(): Found internal renderer interface: %s\n", RENDERER_INTERFACE_VERSION);

    m_pRenderSystem->Init("Engine", 640, 480);

    if(!ClientLib_Load())
    {
        Msg("Failed to find client library!\n");
        return false;
    }

    NET_Init();
    return m_bRunning;
}
void CEngine::Shutdown( void ){
    exit(1);
}

void CEngine::Run( void )
{

    // Random tests
    netaddr_t addr;
    addr = NET_AddrFromString("192.168.72.43", 27015);
    const char* ip = NET_AddrToString(addr);
    
    Msg("%s\n", ip);

    while(m_bRunning)
    {
        m_pInputSystem->Poll();
        InputEvent_t latest = m_pInputSystem->LatestEvent();
        if (latest.type == IE_Quit){
            Msg("Quit\n");
            break;
        }
        
       m_pRenderSystem->StartFrame();
       m_pRenderSystem->EndFrame();
    }
    m_pRenderSystem->Shutdown();
}
