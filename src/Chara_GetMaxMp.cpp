#include "game/actor_params.h"
#include "game/actor.h"


extern "C" int Chara_GetKind(struct Actor *);
extern "C" int Chara_GetMaxMp(struct Actor *actor)
{
    int r = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            r = ((MasterParam *)actor->data)->maxMp;
            break;
        case 1:
            r = ((ServantParam *)actor->data)->maxMp;
            break;
        case 2:
            r = ((EnemyParam *)actor->data)->maxMp;
            break;
        }
    }
    return r;
}
