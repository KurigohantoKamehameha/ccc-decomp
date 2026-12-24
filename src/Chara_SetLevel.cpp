#include "game/actor_params.h"
#include "game/actor.h"
#include "game/chara_funcs.h"

extern "C" {
void Chara_SetLevel(Actor *actor, int v)
{
    if (!actor->data)
        return;
    switch (Chara_GetKind(actor)) {
    case 0:
        ((MasterParam *)actor->data)->level = v;
        break;
    case 1:
        ((ServantParam *)actor->data)->level = v;
        break;
    case 2:
        ((EnemyParam *)actor->data)->level = v;
        break;
    }
}
}
