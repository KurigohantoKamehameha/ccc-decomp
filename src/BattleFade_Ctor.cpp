#include "game/battle_fade.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_BattleFadeEffect;

void *BattleFade_Ctor(BattleFade *arg0) {
    arg0->length = -1;
    arg0->time = 0;
    arg0->from = 0;
    arg0->to = 0;
    arg0->color = 0;
    g_BattleFadeEffect = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
