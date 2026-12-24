#include "game/actor_funcs.h"

extern "C" {
int Chara_GetKind(Actor *actor);
}

int Actor_GetCollisionNode(Actor *actor)
{
    if (Chara_GetKind(actor) != 2)
        return 2;
    return 900;
}
