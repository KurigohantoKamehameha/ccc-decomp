#include "game/actor.h"

extern "C" void LookAt_SetAngles(void*);
extern "C" void Actor_SetLookAtAngles(Actor *actor)
{
    LookAt_SetAngles(((char *)&actor->motion));
}
