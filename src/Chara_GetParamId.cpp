#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetParamId(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            result = ((MasterParam *)actor->data)->id;
            break;
        case 1:
            result = ((ServantParam *)actor->data)->id;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->id;
            break;
        }
    }
    return result;
}
