#include "core/dbg.h"

#include "client.h"
#include "public/irenderer.h"


EXPOSE_INTERFACE(CBaseClient, IClientLib, "ClientVersion0");

IInputSystem* g_InputSystem = NULL;
IRenderSystem* g_RenderSystem = NULL;

int CBaseClient::Init( CreateInterfaceFn engineFactory )
{
    Assert(engineFactory);
    
    Msg("CBaseClient::Init() received engine factory: %p\n", engineFactory);
    int code = 0;
    // Fetch input system
    g_InputSystem = (IInputSystem*)engineFactory(INPUTSYSTEM_INTERFACE_NAME, &code);
    Assert(g_InputSystem);
    // Fetch renderer system
    g_RenderSystem = (IRenderSystem*)engineFactory(RENDERER_INTERFACE_VERSION, &code);
    Assert(g_RenderSystem);
    g_InputSystem->AttachWindow( (Window*)g_RenderSystem->GetWindow() );

    return 1;
}

void CBaseClient::Shutdown() {}
