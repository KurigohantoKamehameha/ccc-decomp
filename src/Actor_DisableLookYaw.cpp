#include "game/actor.h"

extern "C" void LookAt_DisableYaw(void*);
extern "C" void Actor_DisableLookYaw(Actor *actor)
{
    LookAt_DisableYaw(((char *)&actor->motion));
}
