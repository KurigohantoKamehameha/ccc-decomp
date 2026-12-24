#include "game/actor.h"

extern "C" void LookAt_EnableYaw(void*);
extern "C" void Actor_EnableLookYaw(Actor* s){ LookAt_EnableYaw(((char *)&s->motion)); }
