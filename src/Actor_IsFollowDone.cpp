#include "game/actor_funcs.h"

int Actor_IsFollowDone(Actor *actor)
{
    if (!((actor->followFlags & 1) != 0)) {
        return 1;
    }
    return (actor->followFlags & 2);
}
