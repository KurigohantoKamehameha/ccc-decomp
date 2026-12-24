#include "game/actor_params.h"
#include "game/actor.h"

extern "C" {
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
            r = ((ServantParam *)actor->data)->baseId;
            break;
        case 2:
            r = ((EnemyParam *)actor->data)->baseId;
            break;
        }
    }
    return r;
}
}
