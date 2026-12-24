#include "game/actor.h"

extern "C" void LookAt_SetMode(void*);
extern "C" void Actor_SetLookAtMode(Actor* s){ LookAt_SetMode(((char *)&s->motion)); }
