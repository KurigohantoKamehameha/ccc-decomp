#include "game/actor.h"

extern "C" void Actor_SetEyeTexture(Actor *actor, int x)
{
    actor->eyeTextures.current = x;
}
