#include "game/actor.h"

extern "C" void Actor_SetMouthTexture(Actor* s, int x){ s->mouthTextures.current = x; }
