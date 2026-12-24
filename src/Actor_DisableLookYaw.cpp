#include "game/actor.h"

extern "C" void LookAt_DisableYaw(void*);
extern "C" void Actor_DisableLookYaw(Actor* s){ LookAt_DisableYaw(((char *)&s->motion)); }
