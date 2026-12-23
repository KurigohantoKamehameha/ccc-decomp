#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor.h"
extern void *Actor_FindByKind(int);
extern int func_088270A0(void *);
int func_0881B9B0(Actor *o)
{
    void *a;
    if (o->cooldown <= 0 && (a = Actor_FindByKind(0)) != 0) {
        float x = (float)func_088270A0(a);
        if (x / (float)Chara_GetHp(a) >= 0.5f) {
            o->cooldown = 300;
            return 1;
        }
    }
    return 0;
}
