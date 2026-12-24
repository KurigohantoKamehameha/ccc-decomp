#include "game/actor.h"

extern "C" void LookAt_Reset(void*);
extern "C" void Actor_ResetLookAt(Actor* s){ LookAt_Reset(((char *)&s->motion)); }
