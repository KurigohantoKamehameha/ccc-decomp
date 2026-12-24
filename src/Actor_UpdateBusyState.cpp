#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
void Actor_UpdateBusyState(Actor *actor)
{
    int temp_a1;

    temp_a1 = actor->stateFlags & ~3;
    actor->stateFlags = temp_a1;
    if (actor->options & 0xDD0) {
        actor->stateFlags = (int) (temp_a1 | 2);
        return;
    }
    actor->stateFlags = (int) (temp_a1 | 1);
}

#ifdef __cplusplus
}
#endif
