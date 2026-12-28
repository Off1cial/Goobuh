#ifndef ENG_CLIENT_LIB
#define ENG_CLIENT_LIB

// Serve's the purpose of externing the client DLL to the engine

#include "shared/interface.h"
#include "public/clientlib.h"

extern IClientLib *g_ClientLib;

// Wrappers for the interface functions, specialised for the client library
bool ClientLib_Load( void );
void ClientLib_Unload( void );

void ClientLib_Update( void );
CreateInterfaceFn ClientLib_GetFactory( void );

#endif