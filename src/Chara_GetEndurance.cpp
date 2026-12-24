#include "game/actor_params.h"
#include "game/actor.h"
#include "game/chara_funcs.h"

int Chara_GetEndurance(Actor *actor)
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
