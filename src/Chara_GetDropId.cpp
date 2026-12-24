#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetDropId(Actor *actor, int alternate)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ServantParam *params = (ServantParam *)actor->data;
            if (!alternate)
                result = params->dropId;
            else
                result = params->otherDropId;
            break;
        }
        case 2: {
            EnemyParam *params = (EnemyParam *)actor->data;
            if (!alternate)
                result = params->dropId;
            else
                result = params->otherDropId;
            break;
        }
        }
    }
    return result;
}
