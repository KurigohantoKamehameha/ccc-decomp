#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK sceKernelWaitThreadEnd(s32, M2C_UNK);
extern s32 D_08A29A70;
extern s32 D_08A29A78;
extern s32 D_08A29A80;

s32 func_08910164(void) {
    s32 *var_s0;
    s32 *var_s1;
    s32 *var_s2;
    s32 temp_a0;
    s32 var_s3;

    var_s3 = 0;
    var_s2 = &D_08A29A80;
    var_s1 = &D_08A29A70;
    var_s0 = &D_08A29A78;
    do {
        temp_a0 = *var_s2;
        if (temp_a0 > 0) {
            sceKernelWaitThreadEnd(temp_a0, 0);
        }
        if (*var_s1 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s1));
            *var_s1 = 0;
        }
        if (*var_s0 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s0));
            *var_s0 = 0;
        }
        var_s3 += 1;
        var_s2 = (s32 *)((s8 *)var_s2 + 4);
        var_s1 = (s32 *)((s8 *)var_s1 + 4);
        var_s0 = (s32 *)((s8 *)var_s0 + 4);
    } while (var_s3 < 2);
    return 0;
}

#ifdef __cplusplus
}
#endif
