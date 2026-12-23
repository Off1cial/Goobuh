#include <string.h>
#include "core/util/commandline.h"
#include "core/assert.h"

CCommandLine* CommandLine = NULL;

void CCommandLine::CreateCommandLine( int argc, char **argv )
{
    Assert( argc < MAX_PARAMS );
    if (argc >= MAX_PARAMS){
        printf("Command line has too many parameters!\n");
        return;
    }
    
    m_nParamCount = argc;
    for (uint32_t i = 0; i < m_nParamCount; i++){
        m_ppParams[i] = argv[i];
    } 
}

int CCommandLine::FindParam( const char* param )
{   
    // Skip the executable
    for (uint32_t i = 1; i < m_nParamCount; i++){
        if (stricmp(param, m_ppParams[i]) == 0)
            return i;
    }
    return -1;
}

bool CCommandLine::HasParam( const char *param )
{
    return FindParam( param ) >= 1;
}
