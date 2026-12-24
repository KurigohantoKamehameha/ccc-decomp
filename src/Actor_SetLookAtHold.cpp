#include "game/actor.h"

extern "C" void LookAt_SetHold(void*);
extern "C" void Actor_SetLookAtHold(Actor *actor)
{
    LookAt_SetHold(((char *)&actor->motion));
}
