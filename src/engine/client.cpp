#include "clientlib.h"
#include "shared/interface.h"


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
    return NULL != g_ClientLib;

#undef CLPATH
}
