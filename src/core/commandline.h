#ifndef COMMANDLINE_H
#define COMMANDLINE_H

#include "shared/defs.h"

class CCommandLine
{
public:
    //CCommandLine( void );
    //~CCommandLine( void );

    // Create a command line from a string of arguments
    void CreateCommandLine( int argc, char **argv );
    
    int FindParam( const char* param );
    bool HasParam( const char* param );
private:
    static constexpr uint16_t MAX_PARAMS = 256;
    static constexpr uint16_t MAX_PARAM_LENGTH = 128;

    uint32_t m_nParamCount = 0;
    char *m_ppParams[MAX_PARAMS];
};

extern CCommandLine *CommandLine;

#endif
