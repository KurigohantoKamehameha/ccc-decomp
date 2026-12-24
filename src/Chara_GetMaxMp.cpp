#include "game/actor.h"

struct P { char pad[0x12]; short h; char p[(0x50 - 0x16) - 8]; int w50; int w54; };

extern "C" int Chara_GetKind(struct Actor *);
extern "C" int Chara_GetMaxMp(struct Actor *actor)
{
    int r = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            r = ((struct P *)actor->data)->h;
            break;
        case 1:
            r = ((struct P *)actor->data)->w54;
            break;
        case 2:
            r = ((struct P *)actor->data)->w54;
            break;
        }
    }
    return r;
}
