#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "shared/interface.h"
#include "core/dbg.h"

#ifndef _WIN32
#include <dlfcn.h>
#endif



InterfaceEntry *InterfaceEntry::s_pInterfaceRegistry = NULL;

// Constructor that runs on EXPOSE_INTERFACE
// Adds the interface to the registry
InterfaceEntry::InterfaceEntry( InstanceInstantiateFn fn, const char *pName )
    : m_pName(pName)
{
    Msg("Registering interface: %s\n", pName);
    m_pFn = fn;
    m_pNext = s_pInterfaceRegistry;
    s_pInterfaceRegistry = this;
}

// I'm not too sure on the use of the internal split
MODULE_LOCAL void *CreateInterfaceInternal( const char *pName, int *pReturnCode )
{
    InterfaceEntry* entry = NULL;
    Msg("Registry address: %p\n",
    (void*)InterfaceEntry::s_pInterfaceRegistry);
    // Check the linked list of interface entries
    for (entry = InterfaceEntry::s_pInterfaceRegistry; entry; entry = entry->m_pNext){
        if (strcmp(pName, entry->m_pName) == 0){
            if (pReturnCode) *pReturnCode = 1;
            return entry->m_pFn();
        }
    }
    if (pReturnCode) *pReturnCode = 0;
    Msg("Failed to find interface with name: %s\n", pName);
    return NULL;
}

void *CreateInterface( const char *pName, int *pReturnCode )
{
    return CreateInterfaceInternal( pName, pReturnCode );
}

// Apparently this is needed
#ifndef _WIN32
void *GetModuleHandle( const char *pName )
{
    if (!pName){
        return NULL;
    }

    void *handle = dlopen( pName, RTLD_NOW );

    if (NULL == handle){
        // printf? sys_exit?
        printf( "dlopen() has failed on module: %s\nError: %s\n", pName, dlerror() );
        return NULL;
    }

    dlclose(handle); // Decrements the reference count
    return handle;
}
#endif


// Search by module name
// LINUX: It opens and closes the module, so it relies upon it existing elsewhere and managed externally
static void *Sys_GetProcAddress( const char *pModuleName, const char *pProcName )
{
    HMODULE module = GetModuleHandle( pModuleName ); // Which will increment then decrement linux references
    return GetProcAddress( module, pProcName );
}

// Search the loaded module
static void *Sys_GetProcAddress( HMODULE module, const char *pProcName )
{
    return GetProcAddress( module, pProcName );
}


CreateInterfaceFn Sys_GetFactory( SystemModule *pModule )
{
    // Each module exposes a function CreateInterface( const char *, int *)
    // So the macro CREATEINTERFACE_NAME is just "CreateInterface"

    // e.g in client.dll
    // LIB_EXPORT CreateInterface( const char *, int *)
    // Then CreateInterfaceFn factory = Sys_GetFactory(our loaded client.dll)

    if (!pModule)
        return NULL;

    HMODULE module = reinterpret_cast<HMODULE>(pModule);
    return (CreateInterfaceFn)( GetProcAddress( module, CREATEINTERFACE_NAME ) );
}

CreateInterfaceFn Sys_GetFactory( const char *pName )
{
    return (CreateInterfaceFn)Sys_GetProcAddress( pName, CREATEINTERFACE_NAME );
}

CreateInterfaceFn Sys_GetFactoryThis( void )
{
   Dl_info info;
    dladdr((void*)&CreateInterfaceInternal, &info);

    Msg("Factory function: %p, module: %s\n",
        (void*)&CreateInterfaceInternal,
        info.dli_fname);

    return &CreateInterfaceInternal;
}



HMODULE Sys_LoadLibrary( const char *pLibName, bool bDontLoad )
{

    char path[512];
    snprintf(path, 512, "%s%s", BIN_DIR, pLibName);

    #ifdef _WIN32
    // Whatever windows does
    #else
    
    int open_flags = (bDontLoad) ? RTLD_NOW | RTLD_NOLOAD : RTLD_NOW ;
    HMODULE mod = dlopen( path, open_flags );
    if (!mod && !(open_flags & bDontLoad)){
        // If we did want to load the file, and it failed..
        // Try with the lib prefix?
        const char* pError = dlerror();
        if (pError)
            printf( "Error opening lib: %s\n", pError );
    }
    return mod;
    #endif
}
