#ifndef __CORE_ERROR_H__
#define __CORE_ERROR_H__

#include <stdarg.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif



#define ERROR_SHADERCOMPILE "[ShaderCompilation]: "
#define ERROR_VULKAN "[Vulkan]: "
#define ERROR_SDL "[SDL3]: "

void Error (const char* fmt, ...);

enum EngineErrorCode : unsigned int
{
    ENGINE_ERROR_UNSPECIFIED,
    ENGINE_ERROR_VULKAN,
    ENGINE_ERROR_FILESYSTEM,
};


class EngineException
{
public:
    EngineException( EngineErrorCode code, const char* fmt, ... )
        : m_code(code)
    {
        va_list args;
        va_start( args, fmt );

        vsnprintf( m_msg, buff_size, fmt, args );
        va_end( args );
    }


    const EngineErrorCode code() const {
        return m_code;
    }

    const char* message() const {
        return m_msg;
    }
private:

    static constexpr unsigned int buff_size = 256;

    EngineErrorCode m_code = ENGINE_ERROR_UNSPECIFIED;
    char m_msg[buff_size]{};
};


#ifdef __cplusplus
}
#endif

#endif
