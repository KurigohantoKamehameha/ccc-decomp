#include "game/actor_params.h"
#include "game/actor.h"


extern "C" int Chara_GetKind(struct Actor *);
extern "C" int Chara_GetMaxHp(struct Actor *actor)
{
    int r = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            r = ((ServantParam *)actor->data)->maxHp;
            break;
        case 2:
            r = ((EnemyParam *)actor->data)->maxHp;
            break;
        }
    }
    return r;
}
