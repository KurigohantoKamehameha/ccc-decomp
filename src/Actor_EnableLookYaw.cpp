#include "game/actor.h"

extern "C" void LookAt_EnableYaw(void*);
extern "C" void Actor_EnableLookYaw(Actor *actor)
{
    LookAt_EnableYaw(((char *)&actor->motion));
}
