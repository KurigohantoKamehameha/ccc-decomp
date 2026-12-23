#include "game/save.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleUnit_CheckCond(M2C_UNK, M2C_UNK);

void BattleUnit_SetZoom(M2C_UNK arg_pad, s32 arg1, s32 arg2, M2C_UNK arg3, f32 arg0) {
    if (BattleUnit_CheckCond(arg_pad, arg3) != 0) {
        g_GameState.ev[4] = arg1;
        g_GameState.ev[6] = arg2;
        g_GameState.ev[5] = (s32) arg0;
    }
}

#ifdef __cplusplus
}
#endif
