#include "game/actor.h"

struct P { char pad[0x14]; short h; char p[0x48 - 0x16]; int w50; int w54; };

extern "C" int Chara_GetKind(struct Actor *);
extern "C" int Chara_GetMaxHp(struct Actor *actor)
{
    int r = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            r = ((struct P *)actor->data)->w50;
            break;
        case 2:
            r = ((struct P *)actor->data)->w50;
            break;
        }
    }
    return r;
}
