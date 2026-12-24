#include "game/actor.h"

extern "C" void Actor_SetEyeTexture(Actor *actor, int current)
{
    actor->eyeTextures.current = current;
}
