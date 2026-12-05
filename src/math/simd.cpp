#include "math/simd.h"
#include <immintrin.h>

#include <stdio.h>

#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
#endif


namespace detail
{
    inline void cpuid(uint32_t regs[4], uint32_t leaf, uint32_t subleaf = 0)
    {
#if defined(_MSC_VER)
        __cpuidex(reinterpret_cast<int*>(regs), static_cast<int>(leaf), static_cast<int>(subleaf));
#elif defined(__GNUC__) || defined(__clang__)
        __cpuid_count(leaf, subleaf, regs[0], regs[1], regs[2], regs[3]);
#else
        regs[0] = regs[1] = regs[2] = regs[3] = 0;
#endif
    }

    inline uint64_t xgetbv(uint32_t xcr)
    {
#if defined(_MSC_VER)
        return _xgetbv(xcr);
#elif defined(__GNUC__) || defined(__clang__)
        uint32_t eax = 0, edx = 0;
        __asm__ volatile("xgetbv" : "=a"(eax), "=d"(edx) : "c"(xcr));
        return (static_cast<uint64_t>(edx) << 32) | eax;
#else
        return 0;
#endif
    }
} // namespace detail


SIMDMethod SIMDProcessor::GetCapabilities()
{
    SIMDMethod caps = SIMDMethod::None;
    uint32_t regs[4];

    detail::cpuid( regs, 0 );
    uint32_t max_leaf = regs[0];
    if (max_leaf < 1 )
    {
        return caps;
    }

    detail::cpuid( regs, 1 );
    bool sse2_hw = ( regs[3] & (1u << 26)) != 0;  // edx bit 26
    bool osxsave = ( regs[2] & (1u << 27)) != 0;  // ecx bit 27
    bool avx_hw  = ( regs[2] & (1u << 28)) != 0;  // ecx bit 28

    if (sse2_hw)
        caps |= SIMDMethod::SSE2;

    // Verify that the OS can save and restore these registers
    bool os_avx = false;
    bool os_avx512 = false;

    if (osxsave)
    {
        uint64_t xcr0 = detail::xgetbv(0);
        
        os_avx = (xcr0  & 0x6) == 0x6;
        os_avx512 = (xcr0 & 0xE6) == 0xE6;
    }

    if (avx_hw && os_avx)
    {
        caps |= SIMDMethod::AVX;

        if (max_leaf >= 7)
        {
            detail::cpuid( regs, 7, 0 );
            bool avx2_hw = ( regs[1] & (1u << 5)) != 0;
            bool avx512_hw = (regs[1] & (1u << 16)) != 0;

            if (avx2_hw)
                caps |= SIMDMethod::AVX2;
            if (avx512_hw && os_avx512)
                caps |= SIMDMethod::AVX512;
        }
    }
    return caps;
} 




__attribute__((target("avx512f")))
void SIMDProcessor::add_avx512( const float *a, const float *b, float *dst, size_t n )
{
    size_t i = 0;
    // 512 steps
    for (; i + 16 <= n; i += 16)
    {
       __m512 va =  _mm512_loadu_ps( a + i );
       __m512 vb =  _mm512_loadu_ps( b + i );

       __m512 res = _mm512_add_ps( va, vb );
       _mm512_storeu_ps ( dst + i, res );
    }
    // Scalar finish
    for (; i < n; i++)
    {
        dst[i] = a[i] + b[i];
    }
}
__attribute__((target("avx2")))
void SIMDProcessor::add_avx2( const float *a, const float *b, float *dst, size_t n )
{
    size_t i = 0;
    for (; i + 8 <= n; i += 8)
    {
        __m256 va = _mm256_loadu_ps( a + i );
        __m256 vb = _mm256_loadu_ps( b + i );

        __m256 res = _mm256_add_ps( va, vb );
        _mm256_storeu_ps( dst + i, res );
    }

    for (; i < n; i++)
    {
        dst[i] = a[i] + b[i];
    }
}



SIMDProcessor::SIMDProcessor()
{
    SIMDMethod caps = GetCapabilities();

    printf("SSE2:   %d\n", (static_cast<uint16_t>(caps) & 0x1) != 0);
    printf("AVX:    %d\n", (static_cast<uint16_t>(caps) & 0x4) != 0);
    printf("AVX2:   %d\n", (static_cast<uint16_t>(caps) & 0x8) != 0);
    printf("AVX512: %d\n", (static_cast<uint16_t>(caps) & 0x10) != 0);
}