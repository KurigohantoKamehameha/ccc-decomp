#include "game/actor_params.h"
#include "game/actor.h"
#include "game/chara_funcs.h"

int Chara_GetHp(Actor *actor)
{
    int r = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            r = ((ServantParam *)actor->data)->hp;
            break;
        case 2:
            r = ((EnemyParam *)actor->data)->hp;
            break;
        }
    }
    return r;
}
