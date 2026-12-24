#include "game/actor_funcs.h"
#include "game/chara_funcs.h"

extern "C" {
int Actor_CheckMasterMpHalf(Actor *actor)
{
    void *a;
    if (actor->cooldown <= 0 && (a = Actor_FindByKind(0)) != 0) {
        float x = (float)Chara_GetMp((Actor *)a);
        if (x / (float)Chara_GetMaxMp((Actor *)a) >= 0.5f) {
            actor->cooldown = 300;
            return 1;
        }
    }
    return 0;
}
}
