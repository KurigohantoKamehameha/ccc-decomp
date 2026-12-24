#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetEndurance(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->endurance;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->endurance;
            break;
        }
    }
    return result;
}
