#ifndef CONVAR_H
#define CONVAR_H

#include "shared/defs.h"

// ConVar - Console variable, dynamically control engine & gameplay behaviour

class IConvarList;

#define CONVAR_MAX_NAME 64

typedef void (*ConvarOnChangeFn)(void* cvar);

class ConVar
{
public:
    ConVar( const char* pName, float default_value );

    float GetFloat( void );
    bool GetBool( void );

    void SetFloat( float value );
    void SetBool( bool value );

private:
    char* m_pName; // dynamically allocated because fuck it
    static ConVar* s_pRegistry;
    ConVar* m_pNext;
    
    float m_fValue;

    ConvarOnChangeFn m_pChangeFn;
};


#endif
