#include "game/actor.h"

extern "C" void LookAt_Suspend(void*);
extern "C" void Actor_SuspendLookAt(Actor *actor)
{
    LookAt_Suspend(((char *)&actor->motion));
}
