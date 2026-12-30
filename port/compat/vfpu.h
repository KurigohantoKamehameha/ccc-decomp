#ifndef PORT_VFPU_H
#define PORT_VFPU_H

#include "compat.h"

// The register file of the PSP vector unit. Matrix m, column c, row r is v[m * 16 + c * 4 + r].
typedef struct VfpuState {
    float v[128];
    int cc[6];
} VfpuState;

#ifdef __cplusplus
extern "C"
#else
extern
#endif
    PORT_THREAD_LOCAL VfpuState g_Vfpu;

static inline float Vfpu_Float(unsigned int bits)
{
    float value;
    __builtin_memcpy(&value, &bits, 4);
    return value;
}

static inline unsigned int Vfpu_Bits(float value)
{
    unsigned int bits;
    __builtin_memcpy(&bits, &value, 4);
    return bits;
}

static inline float Vfpu_LoadFloat(const void *from)
{
    float value;
    __builtin_memcpy(&value, from, 4);
    return value;
}

static inline void Vfpu_StoreFloat(void *to, float value)
{
    __builtin_memcpy(to, &value, 4);
}

// NaN and infinity are read from the bits, so -ffast-math cannot remove the tests.
static inline int Vfpu_IsNan(float x)
{
    return (Vfpu_Bits(x) & 0x7FFFFFFF) > 0x7F800000;
}

static inline int Vfpu_IsInf(float x)
{
    return (Vfpu_Bits(x) & 0x7FFFFFFF) == 0x7F800000;
}

static inline float Vfpu_Abs(float x)
{
    return Vfpu_Float(Vfpu_Bits(x) & 0x7FFFFFFF);
}

static inline float Vfpu_Clamp(float x, float low, float high)
{
    return x <= low ? low : x >= high ? high : x;
}

static inline float Vfpu_Sign(float x)
{
    return x > 0.0f ? 1.0f : x < 0.0f ? -1.0f : 0.0f;
}

static inline float Vfpu_Sqrt(float x)
{
    return __builtin_sqrtf(x);
}

static inline float Vfpu_Rsq(float x)
{
    return 1.0f / __builtin_sqrtf(x);
}

// The unit counts angles in quarter turns. Whole quarters are exact there, so they are here.
static inline float Vfpu_SinQuarter(float x)
{
    float turn = x - __builtin_floorf(x * 0.25f) * 4.0f;
    if (turn == 0.0f || turn == 2.0f)
        return 0.0f;
    if (turn == 1.0f)
        return 1.0f;
    if (turn == 3.0f)
        return -1.0f;
    return __builtin_sinf(turn * 1.5707963267948966f);
}

static inline float Vfpu_CosQuarter(float x)
{
    return Vfpu_SinQuarter(x + 1.0f);
}

static inline float Vfpu_AsinQuarter(float x)
{
    return __builtin_asinf(x) * 0.63661977236758134f;
}

static inline float Vfpu_IntToFloat(float x, int shift)
{
    return __builtin_ldexpf((float)(int)Vfpu_Bits(x), -shift);
}

#endif
