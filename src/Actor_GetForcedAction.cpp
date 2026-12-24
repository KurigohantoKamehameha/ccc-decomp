#include "game/actor.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK D_FFFF7FFF;

s32 Actor_GetForcedAction(Actor *actor)
{
    s32 temp_a1;

    temp_a1 = actor->stateFlags;
    if (!(temp_a1 & 0x8000)) {
        return -1;
    }
    actor->stateFlags = (s32) (temp_a1 & (s32) &D_FFFF7FFF);
    return 0xF;
}

#ifdef __cplusplus
}
#endif
