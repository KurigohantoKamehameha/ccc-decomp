#include "game/actor.h"

struct B { short f0; short f2; short f4; };

int Chara_GetKind(struct Actor *);
void Chara_SetLevel(struct Actor *actor, int v)
{
    if (!((struct B *)actor->data)) return;
    switch (Chara_GetKind(actor)) {
    case 0:
        ((struct B *)actor->data)->f2 = v;
        break;
    case 1:
        ((struct B *)actor->data)->f4 = v;
        break;
    case 2:
        ((struct B *)actor->data)->f4 = v;
        break;
    }
}
