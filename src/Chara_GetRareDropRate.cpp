#include "game/actor_params.h"
#include "game/actor.h"
#include "game/chara_funcs.h"

short Chara_GetRareDropRate(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->rareDropRate;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->rareDropRate;
            break;
        }
    }
    return result;
}
