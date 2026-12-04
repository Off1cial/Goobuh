#ifndef __SIMDPROCESSOR_H__
#define __SIMDPROCESSOR_H__


#include <stdint.h>
#include <stdlib.h>
// A class that you can load data into and get your speedy result




#define SIMDARGS float *a, float *b, float *dst, size_t n


enum class SIMDMethod : uint16_t
{
    None = 0x0,
    SSE2 = 0x1,
    AVX = 0x4,
    AVX2 = 0x8,
    AVX512 = 0x10,
};

inline SIMDMethod operator | ( SIMDMethod a, SIMDMethod b )
{
    return static_cast<SIMDMethod>(
            static_cast<uint16_t>(a) |
            static_cast<uint16_t>(b)
            );
}

inline SIMDMethod& operator |= ( SIMDMethod& a, SIMDMethod b )
{
    a = a | b;
    return a;
}


class SIMDProcessor
{
public:

    // Inline?
    void Add (float *a, float *b, float *dst, size_t n);
    void Subtract ( SIMDARGS );
    void MultiplyAdd ( SIMDARGS );

    void memset (void* src, char c, size_t n);
    void memcpy (void* dst, void* src, size_t n);

    void add_sse2  ( const float *a, const float *b, float *dst, size_t n );
    void add_avx   ( const float *a, const float *b, float *dst, size_t n );
    void add_avx2  ( const float *a, const float *b, float *dst, size_t n );
    void add_avx512( const float *a, const float *b, float *dst, size_t n );

private:




    SIMDMethod GetCapabilities();

    SIMDMethod m_capabilities = SIMDMethod::None;
    float* m_line0, *m_line1;
};


#undef SIMDARGS



#endif
