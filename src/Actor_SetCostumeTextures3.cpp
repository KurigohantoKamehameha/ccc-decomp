#include "game/actor.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Actor_ApplyCostumeTextures(void *);
void Actor_SetCostumeTextures3(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((arg1 >= 0) && (arg1 < 5)) {
        arg0->costumeTextures.current = arg1;
    }
    if ((arg2 >= 0) && (arg2 < 5)) {
        arg0->costumeTextures.f14 = arg2;
    }
    if ((arg3 >= 0) && (arg3 < 6)) {
        arg0->costumeTextures.f18 = arg3;
    }
    Actor_ApplyCostumeTextures(arg0);
}

#ifdef __cplusplus
}
#endif
