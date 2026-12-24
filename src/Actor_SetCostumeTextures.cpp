#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
void Actor_ApplyCostumeTextures(void *);
void Actor_SetCostumeTextures(Actor *actor, int current, int arg2)
{
    if ((current >= 0) && (current < 5)) {
        actor->costumeTextures.current = current;
    }
    if ((arg2 >= 0) && (arg2 < 5)) {
        actor->costumeTextures.part1 = arg2;
    }
    actor->costumeTextures.part2 = -1;
    Actor_ApplyCostumeTextures(actor);
}

#ifdef __cplusplus
}
#endif
