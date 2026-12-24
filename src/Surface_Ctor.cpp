#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK Surface_vtable;

void *Surface_Ctor(void *surface)
{
    M2C_FIELD(surface, M2C_UNK **, 0x44) = &Surface_vtable;
    M2C_FIELD(surface, f32 *, 0) = 0.0f;
    M2C_FIELD(surface, f32 *, 4) = 0.0f;
    M2C_FIELD(surface, f32 *, 0x10) = 1.0f;
    M2C_FIELD(surface, f32 *, 0x14) = 1.0f;
    M2C_FIELD(surface, s32 *, 0x20) = -1;
    M2C_FIELD(surface, s32 *, 0x24) = 0;
    M2C_FIELD(surface, s32 *, 0x28) = 0;
    M2C_FIELD(surface, f32 *, 0x30) = 0.0f;
    M2C_FIELD(surface, s32 *, 0x34) = 0;
    M2C_FIELD(surface, s32 *, 0x38) = 0;
    M2C_FIELD(surface, s32 *, 0x3C) = 0;
    M2C_FIELD(surface, s32 *, 0x40) = 0;
    Surface_SetResource(surface, -1);
    return surface;
}

#ifdef __cplusplus
}
#endif
