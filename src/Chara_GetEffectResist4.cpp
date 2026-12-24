#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" short Chara_GetEffectResist4(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->effectResist4;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->effectResist4;
            break;
        }
    }
    return result;
}
