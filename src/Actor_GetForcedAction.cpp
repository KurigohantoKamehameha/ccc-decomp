#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_FFFF7FFF;

int Actor_GetForcedAction(Actor *actor)
{
    int temp_a1;

    temp_a1 = actor->stateFlags;
    if (!(temp_a1 & 0x8000)) {
        return -1;
    }
    actor->stateFlags = (int) (temp_a1 & (int) &D_FFFF7FFF);
    return 0xF;
}

#ifdef __cplusplus
}
#endif
