#ifndef DBG_H
#define DBG_H


#ifdef _DEBUG
#define Assert( _exp ) _AssertInternal( !!(_exp), "Assertion Failed:\nFile: %s\nLine: %d\n", __FILE__, __LINE__ )
#define Msg( ... ) _MsgInternal( __VA_ARGS__ )
#else
#define Assert( _exp ) (void*)0
#define Msg( ... ) (void*)0
#pragma GCC diagnostic ignored "-Wunused-value"
 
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
    EngineException( EngineErrorCode code, const char* fmt, ... );

    EngineErrorCode code() const {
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


// Don't call directly
void _AssertInternal( int condition, const char* fmt, ... );
void _MsgInternal( const char* fmt, ... );

#endif
