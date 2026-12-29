#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_Init(ActorMotion *motion, float range, Model *model, Actor *actor, int charaId)
{
    motion->model = model;
    motion->actor = actor;
    LookAt_ReadHeadPose(motion, model);
    float pitch = motion->headAngles.x;
    float yaw = motion->headAngles.y;
    motion->pitch.origin = pitch;
    motion->pitch.goal = pitch;
    motion->pitch.current = 0.0f;
    motion->yaw.origin = yaw;
    motion->yaw.goal = yaw;
    motion->yaw.current = 0.0f;
    LookAt_SetRange(motion, range);
    LookAt_SetMode(motion, LOOK_AT_NONE);
    motion->charaId = charaId;
}
