#include "game/actor.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Actor_ApplyCostumeTextures(void *);
void Actor_SetCostumeTextures(Actor *actor, s32 current, s32 arg2)
{
    if ((current >= 0) && (current < 5)) {
        actor->costumeTextures.current = current;
    }
    if ((arg2 >= 0) && (arg2 < 5)) {
        actor->costumeTextures.f14 = arg2;
    }
    actor->costumeTextures.f18 = -1;
    Actor_ApplyCostumeTextures(actor);
}

#ifdef __cplusplus
}
#endif
