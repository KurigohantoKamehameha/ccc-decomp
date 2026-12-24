#include "game/actor.h"

extern "C" void LookAt_IsTurnDone(void*);
extern "C" void Actor_IsLookAtDone(Actor* s){ LookAt_IsTurnDone(((char *)&s->motion)); }
