#include "game/actor.h"

extern "C" void LookAt_EnableBody(void*);
extern "C" void Actor_EnableLookBody(Actor* s){ LookAt_EnableBody(((char *)&s->motion)); }
