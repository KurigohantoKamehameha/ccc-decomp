#include "game/battle.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
f32 GameCamera_GetNear(s32);
f32 GameCamera_GetFar(s32);
extern s32 g_Camera;

void Battle_SaveClip(Battle *battle)
{
    battle->savedNear = GameCamera_GetNear(g_Camera);
    battle->savedFar = GameCamera_GetFar(g_Camera);
}

#ifdef __cplusplus
}
#endif
