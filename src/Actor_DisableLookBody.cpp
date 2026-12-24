#include "game/actor.h"

extern "C" void LookAt_DisableBody(void*);
extern "C" void Actor_DisableLookBody(Actor *actor)
{
    LookAt_DisableBody(((char *)&actor->motion));
}
