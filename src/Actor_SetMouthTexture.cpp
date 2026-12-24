#include "game/actor.h"

extern "C" void Actor_SetMouthTexture(Actor *actor, int x)
{
    actor->mouthTextures.current = x;
}
