#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
void Actor_ApplyCostumeTextures(void *);
void Actor_SetCostumeTextures3(Actor *actor, int current, int arg2, int arg3)
{
    if ((current >= 0) && (current < 5)) {
        actor->costumeTextures.current = current;
    }
    if ((arg2 >= 0) && (arg2 < 5)) {
        actor->costumeTextures.part1 = arg2;
    }
    if ((arg3 >= 0) && (arg3 < 6)) {
        actor->costumeTextures.part2 = arg3;
    }
    Actor_ApplyCostumeTextures(actor);
}

#ifdef __cplusplus
}
#endif
