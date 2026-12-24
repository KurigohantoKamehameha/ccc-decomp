#include "game/actor_motion.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 LookTurn_IsDone(s32);

s32 LookAt_IsTurnDone(ActorMotion *motion)
{
    s32 var_s1;

    var_s1 = 0;
    if ((LookTurn_IsDone((int)&motion->y) != 0) && (LookTurn_IsDone((int)&motion->x) != 0)) {
        var_s1 = 1;
    }
    return var_s1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
