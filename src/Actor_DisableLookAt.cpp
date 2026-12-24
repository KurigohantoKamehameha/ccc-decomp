#include "game/actor.h"

extern "C" void LookAt_Disable(void*);
extern "C" void Actor_DisableLookAt(Actor *actor)
{
    LookAt_Disable(((char *)&actor->motion));
}
