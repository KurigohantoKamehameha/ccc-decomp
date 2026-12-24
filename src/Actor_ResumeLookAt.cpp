#include "game/actor.h"

extern "C" void LookAt_Resume(void*);
extern "C" void Actor_ResumeLookAt(Actor *actor)
{
    LookAt_Resume(((char *)&actor->motion));
}
