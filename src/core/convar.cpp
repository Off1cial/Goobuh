#include "public/convar.h"
#include "core/dbg.h"

ConVar* ConVar::s_pRegistry = NULL;

ConVar::ConVar( const char *pName, float defaultValue )
{   
    int len = strlen(pName);
    Assert( 0 < len && len <= CONVAR_MAX_NAME );
    m_pName = (char*)calloc(1, len + 1);

    strncpy( m_pName, pName, len);
    m_pName[len] = 0;

    m_fValue = defaultValue;

    m_pNext = s_pRegistry;
    s_pRegistry = this;
}
