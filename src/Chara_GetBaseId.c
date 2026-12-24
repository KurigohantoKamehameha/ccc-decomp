#include "game/actor.h"

struct B { short f0; short f2; };

int Chara_GetKind(struct Actor *);
int Chara_GetBaseId(struct Actor *actor)
{
    int r = 0x22;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            r = 0x1F;
            break;
        case 1:
            r = ((struct B *)actor->data)->f2;
            break;
        case 2:
            r = ((struct B *)actor->data)->f2;
            break;
        }
    }
    return r;
}
