#include "game/actor.h"

extern "C" void LookAt_Resume(void*);
extern "C" void Actor_ResumeLookAt(Actor* s){ LookAt_Resume(((char *)&s->motion)); }
