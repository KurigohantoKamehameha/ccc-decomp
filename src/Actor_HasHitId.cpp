#include "game/actor_funcs.h"

int Actor_HasHitId(Actor *actor, int v)
{
    for (int i = 0; i < 16; i++)
        if (actor->hitIds[i] == v)
            return 1;
    return 0;
}
