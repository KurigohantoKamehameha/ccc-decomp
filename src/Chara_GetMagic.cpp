#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetMagic(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->magic;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->magic;
            break;
        }
    }
    return result;
}
