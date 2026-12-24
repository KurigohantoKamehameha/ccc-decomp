#include "game/actor_funcs.h"

extern "C" {
int Chara_GetLevel(Actor *actor);
}

int Actor_CompareLevel(Actor *actor, Actor *other)
{
    int result;
    int otherLevel = Chara_GetLevel(other);
    int level = Chara_GetLevel(actor);
    if (otherLevel - level >= 4) {
        result = 0;
    } else {
        if (otherLevel - level < -1) {
            result = 2;
        } else {
            result = 1;
        }
    }
    return result;
}
