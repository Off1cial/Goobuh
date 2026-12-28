#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "dbg.h"


void _AssertInternal( int condition, const char* fmt, ... )
{
    if (condition)
        return;

    va_list list;
    va_start( list, fmt );
    vprintf( fmt, list );
    va_end( list );
    exit(1);
}

void _AssertInternal( void* ptr, const char* fmt, ... )
{
    if (ptr != NULL)
        return;

    va_list list;
    va_start( list, fmt );
    vprintf( fmt, list );
    va_end( list );
    exit(1);
}

void _MsgInternal( const char* fmt, ... )
{
    va_list list;
    va_start( list, fmt );
    vprintf( fmt, list );
    va_end( list );
}



EngineException::EngineException( EngineErrorCode code, const char* fmt, ... )
    : m_code(code)
{
    va_list args;
    va_start( args, fmt );

    vsnprintf( m_msg, buff_size, fmt, args );
    va_end( args );
}
