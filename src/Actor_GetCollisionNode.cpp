#include "game/actor_funcs.h"
#include "game/chara_funcs.h"

int Actor_GetCollisionNode(Actor *actor)
{
    if (Chara_GetKind(actor) != 2)
        return 2;
    return 900;
}
