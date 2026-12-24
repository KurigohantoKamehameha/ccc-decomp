#include "game/actor.h"

extern "C" void LookAt_Reset(void*);
extern "C" void Actor_ResetLookAt(Actor *actor)
{
    LookAt_Reset(((char *)&actor->motion));
}
