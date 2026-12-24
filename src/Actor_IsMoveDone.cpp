#include "game/actor_funcs.h"

int Actor_IsMoveDone(Actor *actor)
{
    if (actor->moving != 0) {
        return 0;
    }
    return 1;
}
