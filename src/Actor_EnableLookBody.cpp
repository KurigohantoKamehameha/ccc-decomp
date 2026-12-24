#include "game/actor.h"

extern "C" void LookAt_EnableBody(void*);
extern "C" void Actor_EnableLookBody(Actor *actor)
{
    LookAt_EnableBody(((char *)&actor->motion));
}
