#include "game/funcs.h"
#include "game/protos.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void RenderTask_Clear(void *arg0)
{
    s32 var_t0;
    void *var_a1;
    void *var_a2;
    void *var_a3;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = -1;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x184) = -1;
    M2C_FIELD(arg0, s32 *, 0x190) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = -1;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = -1;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    var_t0 = 0;
    var_a3 = arg0;
    var_a2 = arg0;
    var_a1 = arg0;
    do {
        M2C_FIELD(var_a3, s32 *, 0x48) = 0;
        M2C_FIELD(var_a3, f32 *, 0x34) = 0.0f;
        M2C_FIELD(var_a3, f32 *, 0x38) = 0.0f;
        M2C_FIELD(var_a2, s32 *, 0xA4) = 0;
        M2C_FIELD(var_a2, f32 *, 0x94) = 100.0f;
        M2C_FIELD(var_a2, f32 *, 0x98) = 100.0f;
        M2C_FIELD(var_a2, s32 *, 0xF8) = 0;
        M2C_FIELD(var_a2, f32 *, 0xE8) = 0.0f;
        M2C_FIELD(var_a2, f32 *, 0xEC) = 0.0f;
        M2C_FIELD(var_a1, s32 *, 0x150) = 0;
        var_t0 += 1;
        var_a3 = (void *)((s8 *)var_a3 + 0x20);
        var_a2 = (void *)((s8 *)var_a2 + 0x1C);
        var_a1 = (void *)((s8 *)var_a1 + 0x18);
    } while (var_t0 < 3);
    Vfpu_Mat4Identity(((void *)((s8 *)arg0 + 0x1A0)));
}

#ifdef __cplusplus
}
#endif
