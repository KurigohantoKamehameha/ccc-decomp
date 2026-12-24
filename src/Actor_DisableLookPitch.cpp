#include "game/actor.h"

extern "C" void LookAt_DisablePitch(void*);
extern "C" void Actor_DisableLookPitch(Actor* s){ LookAt_DisablePitch(((char *)&s->motion)); }
