#include "game/actor.h"

extern "C" void LookAt_ClearHold(void*);
extern "C" void Actor_ClearLookAtHold(Actor* s){ LookAt_ClearHold(((char *)&s->motion)); }
