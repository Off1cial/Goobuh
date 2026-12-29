#include <stdio.h>

#include "core/commandline.h"
#include "core/utlvector.h"

#include "shared/interface.h"
#include "public/enginelib.h"


IEngineLib* g_EngineLib = NULL;


static bool LoadEngine( void )
{
#ifdef _WIN32
#define ENGPATH "engine.dll"
#else 
#define ENGPATH "libengine.so"
#endif

    HMODULE engineModule = Sys_LoadLibrary( ENGPATH, false );
    if (!engineModule){

        Msg("Failed to find engine module: %s\n", ENGPATH);
        return false;

    }

    CreateInterfaceFn factory = Sys_GetFactory(reinterpret_cast<SystemModule*>(engineModule));
    if (!factory){
        Msg("Failed to find engine interface factory");
        return false;
    }

    int code = 0;
    g_EngineLib = (IEngineLib*)factory("EngineVersion0", &code);

    return NULL != g_EngineLib;
#undef ENGPATH
}


int main(int argc, char *argv[])
{
    for (int i = 0; i < argc; i++){
        printf("%s\n", argv[i]);
    }
    
    CommandLine = new CCommandLine;
    CommandLine->CreateCommandLine( argc, argv );
    
    CUtlVector<int> my_vector( 2 );
    my_vector.AddToHead(3);
    my_vector.AddToTail(2);
    my_vector.AddToHead(2);

    printf("Hello, world!\nHas -hello = %d\n", CommandLine->HasParam("-hello"));


    LoadEngine();
    if (g_EngineLib){
        g_EngineLib->Init();
    }

    g_EngineLib->Run();

    return 0;
}
