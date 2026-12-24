#include "game/actor.h"

struct Q { int v[4]; };

extern "C" void Actor_GetHeadPos(Actor *, Q *); extern "C" int Actor_GetRotation(Actor *); extern "C" void LookAt_StartMode(void *, int, Q *, int);
extern "C" void Actor_StartLookAtMode(Actor *actor, int mode)
{
    Q q;
    int *m = ((int *)&actor->motion.vtable);
    Actor_GetHeadPos(actor, &q);
    LookAt_StartMode(m, mode, &q, Actor_GetRotation(actor));
}
