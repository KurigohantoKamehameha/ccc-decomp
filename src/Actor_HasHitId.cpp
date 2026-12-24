#include "game/actor.h"

extern "C" int Actor_HasHitId(struct Actor *actor, int v)
{
    for (int i = 0; i < 16; i++) if (actor->hitIds[i] == v) return 1;
    return 0;
}
