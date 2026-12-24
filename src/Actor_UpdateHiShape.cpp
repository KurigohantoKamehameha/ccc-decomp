#include "game/funcs.h"
#include "game/actor.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK s_hiShape;

void Actor_UpdateHiShape(Actor *actor, s32 arg1)
{
    if (actor->hiShapeShown == 0) {
        Model_ShowMesh((int)(((void *)((char *)&actor->resource))), (void *)((s32) &s_hiShape), (arg1 == 1) & 0xFF);
    }
}

#ifdef __cplusplus
}
#endif
