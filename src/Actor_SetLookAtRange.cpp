#include "game/actor.h"

extern "C" void LookAt_SetRange(void*);
extern "C" void Actor_SetLookAtRange(Actor *actor)
{
    LookAt_SetRange(((char *)&actor->motion));
}
