#include "game/actor.h"

extern "C" void LookAt_Enable(void*);
extern "C" void Actor_EnableLookAt(Actor* s){ LookAt_Enable(((char *)&s->motion)); }
