#include "game/actor_funcs.h"

void Actor_SetEyeTexture(Actor *actor, int current)
{
    actor->eyeTextures.current = current;
}
