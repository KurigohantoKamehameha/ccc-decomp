#include "game/actor.h"

extern "C" void Actor_SetEyeTexture(Actor* s, int x){ s->eyeTextures.current = x; }
