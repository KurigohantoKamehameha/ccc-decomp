#include "game/actor.h"

extern "C" void LookAt_SyncToPose(void*);
extern "C" void Actor_SyncLookAt(Actor *actor)
{
    LookAt_SyncToPose(((char *)&actor->motion));
}
