#ifndef DEFS_H
#define DEFS_H

#include <memory>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include <ctype.h>


#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <windows.h>
    #define stricmp _stricmp
#else
    #define stricmp strcasecmp
#endif

#undef FORCEINLINE
#if defined(_MSC_VER)
    #define FORCEINLINE static __forceinline
#elif defined(__GNUC__) || defined(__clang__)
    #define FORCEINLINE inline __attribute__((always_inline))
#else
    #define FORCEINLINE static inline
#endif

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#define CLAMP( val, lb, ub ) (MAX(MIN(val, ub), lb))

#ifdef __cplusplus

template <typename T>
inline bool IsPowerOfTwo( T x )
{
    return ( x & (x - (T)1) ) == (T)0;
}

template <typename T>
inline T AlignValue( T value, uintptr_t alignment )
{
    return (T) ( ((uintptr_t)value + alignment - 1) & ~(alignment - 1));
}

#define DECLARE_CLASS(derived, base) \
    using ThisClass = derived; \
    using BaseClass = base;
#endif


#endif
