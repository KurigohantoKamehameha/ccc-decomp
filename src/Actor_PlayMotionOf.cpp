#include "game/actor_funcs.h"

extern "C" {
extern float MotionSet_GetLength(void *, int, int);
extern void MotionSet_PlayFrom(void *, void *, int, int, int, unsigned int, float);

void Actor_PlayMotionOf(Actor *actor, Actor *source, int arg, int mode, float value)
{
    if (mode == 13 || 14 == mode) {
        mode = actor->turnSpeed > 0.0f ? 14 : 13;
        if (0.0f == MotionSet_GetLength(actor->motionSet, -1, mode))
            mode = 3;
    }
    MotionSet_PlayFrom(
        actor->motionSet, source->motionSet, arg, mode, source->id, source->settings->flags & 0x40, value);
}
}
