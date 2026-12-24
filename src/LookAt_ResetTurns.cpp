#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

extern "C" {
inline signed char *inline_fn(void *arg0)
{
    return ((signed char *)arg0) + 0x28;
}

void LookAt_ResetTurns(ActorMotion *motion)
{
    motion->x.origin = (float)motion->offset.x;
    motion->x.current = 0.0f;
    motion->x.elapsed = 0;
    motion->x.duration = 0;
    motion->x.start = 0.0f;
    *((float *)(((signed char *)motion) + ((unsigned short)0x2C))) = 0.0f;
    motion->x.goal = 0.0f;
    *((float *)inline_fn(motion)) = 0;
    motion->y.origin = (float)motion->offset.y;
    motion->y.current = 0.0f;
    motion->y.elapsed = 0;
    motion->y.duration = 0;
    motion->y.start = 0.0f;
    motion->y.base = 0;
    motion->y.goal = 0.0f;
    motion->y.target = 0.0f;
}
}
