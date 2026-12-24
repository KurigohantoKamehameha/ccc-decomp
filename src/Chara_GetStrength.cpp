#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetStrength(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->strength;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->strength;
            break;
        }
    }
    return result;
}
