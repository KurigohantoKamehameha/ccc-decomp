#include "game/vec.h"

extern "C" void Actor_SetPos(void *, float, float, float);
extern "C" void Actor_SetPosVec(void *a, struct Vec3 *v)
{
    Actor_SetPos(a, v->x, v->y, v->z);
}
