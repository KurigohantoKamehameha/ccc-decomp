#include "game/actor.h"

extern "C" void LookAt_SyncToPose(void*);
extern "C" void Actor_SyncLookAt(Actor* s){ LookAt_SyncToPose(((char *)&s->motion)); }
