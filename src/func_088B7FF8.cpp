#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern s32 D_08A29340;
extern s32 D_08A29344;

void func_088B7FF8(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
    Layout_ClearFlags(arg0, D_08A29344);
    Layout_ClearFlags(arg0, D_08A29340);
}

#ifdef __cplusplus
}
#endif
