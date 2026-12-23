#include "game/actor.h"

extern float MotionSet_GetLength(void *, int, int);
extern void MotionSet_PlayFrom(void *, void *, int, int, int, unsigned int, float);
void Actor_PlayMotionOf(Actor *a, Actor *b, int arg, int mode, float value)
{
    if (mode == 13 || 14 == mode) {
        mode = a->turnSpeed > 0.0f ? 14 : 13;
        if (0.0f == MotionSet_GetLength(a->model, -1, mode))
            mode = 3;
    }
    MotionSet_PlayFrom(a->model, b->model, arg, mode, b->id, b->settings->flags & 0x40, value);
}
