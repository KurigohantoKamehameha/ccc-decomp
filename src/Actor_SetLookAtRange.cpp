#include "game/actor.h"

extern "C" void LookAt_SetRange(void*);
extern "C" void Actor_SetLookAtRange(Actor* s){ LookAt_SetRange(((char *)&s->motion)); }
