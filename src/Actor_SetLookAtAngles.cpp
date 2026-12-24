#include "game/actor.h"

extern "C" void LookAt_SetAngles(void*);
extern "C" void Actor_SetLookAtAngles(Actor* s){ LookAt_SetAngles(((char *)&s->motion)); }
