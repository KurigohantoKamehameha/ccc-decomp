#include "game/actor_funcs.h"

void Actor_PlayMotion(Actor *actor, int motion, int mode, float frame)
{
    Actor_PlayMotionOf(actor, actor, motion, mode, frame);
}
