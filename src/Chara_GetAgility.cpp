#include "game/actor_params.h"
#include "game/actor.h"
#include "game/chara_funcs.h"

int Chara_GetAgility(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->agility;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->agility;
            break;
        }
    }
    return result;
}
