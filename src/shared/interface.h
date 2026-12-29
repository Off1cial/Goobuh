#ifndef INTERFACE_H
#define INTERFACE_H

// Windows-linux fixeroonies

#ifdef _WIN32
    #define LIB_EXPORT __declspec(dllexport)
#else
    #define LIB_EXPORT __attribute__((visibility("default")))
    // Things that exist on windows, not on linux but can be easily substituted
    // Removes the need for many more #ifdef _WIN32's down the line
    #define GetProcAddress dlsym
    #define HMODULE void*
#endif


#ifdef _WIN32
#define MODULE_LOCAL
#else
#define MODULE_LOCAL __attribute__((visibility("hidden")))
#endif

typedef void* (*CreateInterfaceFn)( const char *pName, int *pReturnCode );
typedef void* (*InstanceInstantiateFn)();

class SystemModule;

class MODULE_LOCAL InterfaceEntry
{
public:
    InterfaceEntry( InstanceInstantiateFn fn, const char *pName );
public:
    InstanceInstantiateFn m_pFn;
    const char *m_pName;

    InterfaceEntry* m_pNext;
    static InterfaceEntry* s_pInterfaceRegistry;
};

extern "C" LIB_EXPORT void* CreateInterface( const char *pName, int *pReturnCode );

MODULE_LOCAL void* CreateInterfaceInternal(
    const char* pName,
    int* pReturnCode
);

// Search by name or pointer comparison
extern CreateInterfaceFn Sys_GetFactory( SystemModule *pModule );
extern CreateInterfaceFn Sys_GetFactory( const char *pName );
MODULE_LOCAL CreateInterfaceFn Sys_GetFactoryThis( void ); // No arguments, we know who we are

// bDontLoad: Just return the handle if it's loaded
extern SystemModule *Sys_LoadModule( const char *pModuleName, bool bDontLoad = false );
extern void          Sys_UnloadModule( SystemModule* pModule );


HMODULE Sys_LoadLibrary( const char *pLibName, bool bDontLoad );

// Macro that
// 1. Creates the function that returns a pointer to the derived class, then cast to an interface pointer
// 2. Creates the interface entry that uses that function, so that it can be found when requested
#define EXPOSE_INTERFACE(className, interfaceName, versionName) \
    static void* __Create##className##_interface(){ return static_cast<interfaceName*>( new className ); } \
    static InterfaceEntry __g_Create##className##_reg(__Create##className##_interface, versionName);



#define EXPOSE_SINGLETON_INTERFACE(className, interfaceName, versionName) \
    static className __g_##className##_instance; \
    static void* __Create##className##_interface() \
    { \
        return static_cast<interfaceName*>(&__g_##className##_instance); \
    } \
    static InterfaceEntry __g_Create##className##_reg( \
        __Create##className##_interface, versionName \
    );


// In order to find the symbols for the factory functions, they need a consistent name
#define CREATEINTERFACE_NAME "CreateInterface"

#endif
