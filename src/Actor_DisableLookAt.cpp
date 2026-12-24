#include "game/actor.h"

extern "C" void LookAt_Disable(void*);
extern "C" void Actor_DisableLookAt(Actor* s){ LookAt_Disable(((char *)&s->motion)); }
