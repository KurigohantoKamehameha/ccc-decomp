#include "game/actor.h"

extern "C" void LookAt_Enable(void*);
extern "C" void Actor_EnableLookAt(Actor *actor)
{
    LookAt_Enable(((char *)&actor->motion));
}
