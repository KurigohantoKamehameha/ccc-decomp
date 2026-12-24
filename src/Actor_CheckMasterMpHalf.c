#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor.h"
extern void *Actor_FindByKind(int);
extern int Chara_GetMp(void *);
int Actor_CheckMasterMpHalf(Actor *actor)
{
    void *a;
    if (actor->cooldown <= 0 && (a = Actor_FindByKind(0)) != 0) {
        float x = (float)Chara_GetMp(a);
        if (x / (float)Chara_GetMaxMp(a) >= 0.5f) {
            actor->cooldown = 300;
            return 1;
        }
    }
    return 0;
}
