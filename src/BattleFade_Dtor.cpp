#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_BattleFadeEffect;

void BattleFade_Dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        g_BattleFadeEffect = 0;
        if (arg1 & 1) {
            Mem_Free((void *) arg0);
        }
    }
}

#ifdef __cplusplus
}
#endif
