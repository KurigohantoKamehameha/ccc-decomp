#include "game/actor.h"

extern "C" void LookAt_IsTurnDone(void*);
extern "C" void Actor_IsLookAtDone(Actor *actor)
{
    LookAt_IsTurnDone(((char *)&actor->motion));
}
