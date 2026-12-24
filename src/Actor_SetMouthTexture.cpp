#include "game/actor.h"

extern "C" void Actor_SetMouthTexture(Actor *actor, int current)
{
    actor->mouthTextures.current = current;
}
