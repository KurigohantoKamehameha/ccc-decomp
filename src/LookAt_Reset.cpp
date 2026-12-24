#include "game/actor_motion.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void LookAt_SetMode(void *, int);
void LookAt_SetRange(void *, float);
void LookAt_Reset(ActorMotion *motion)
{
    f32 temp_f13;
    f32 temp_f14;

    temp_f13 = motion->offset.x;
    temp_f14 = motion->offset.y;
    motion->x.origin = temp_f13;
    motion->x.goal = temp_f13;
    motion->x.current = 0.0f;
    motion->y.origin = temp_f14;
    motion->y.goal = temp_f14;
    motion->y.current = 0.0f;
    LookAt_SetRange(motion, 3.0f);
    LookAt_SetMode(motion, -1);
}

#ifdef __cplusplus
}
#endif
