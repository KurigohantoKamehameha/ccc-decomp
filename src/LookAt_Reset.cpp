#include "game/actor_motion.h"

#ifdef __cplusplus
extern "C" {
#endif
void LookAt_SetMode(void *, int);
void LookAt_SetRange(void *, float);

void LookAt_Reset(ActorMotion *motion)
{
    float temp_f13;
    float temp_f14;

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
