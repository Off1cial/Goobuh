#include "core/dbg.h"
#include "shared/interface.h"

#include "clientlib.h"

IClientLib *g_ClientLib = NULL;
HMODULE clientModule = NULL;


bool ClientLib_Load( void )
{
#ifdef LINUX
#define CLPATH "libclient.so"
#else 
#define CLPATH "client.dll"
#endif


    clientModule = Sys_LoadLibrary(CLPATH, false);
    if (!clientModule)
        return false;
    
    
    CreateInterfaceFn factory = Sys_GetFactory(
            reinterpret_cast<SystemModule*>(clientModule));
    if (!factory)
        return false;
    
    int code = 0;
    g_ClientLib = (IClientLib*)factory("ClientVersion0", &code);
    
    CreateInterfaceFn engineFactory = Sys_GetFactoryThis();
    Msg("Engine factory: %p\n", engineFactory);
    g_ClientLib->Init( engineFactory );

    return NULL != g_ClientLib;

#undef CLPATH
}
