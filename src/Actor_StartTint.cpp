#include "game/actor_funcs.h"

void Actor_StartTint(Actor *actor, int tintMode, int tintFrom, int tintTo, int tintLength)
{
    actor->tintMode = tintMode;
    actor->tintFrom = tintFrom;
    actor->tintTo = tintTo;
    actor->tintLength = tintLength;
    actor->tintTime = 0;
}
