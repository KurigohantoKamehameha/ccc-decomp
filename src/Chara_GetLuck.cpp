#include "game/actor_params.h"
#include "game/actor.h"

extern "C" {
extern int Chara_GetKind(Actor *);

int Chara_GetLuck(Actor *actor)
{
    int r = -1;
    if (actor->data) {
        int k = Chara_GetKind(actor);
        if (k < 2) {
            if (k > 0)
                r = ((ServantParam *)actor->data)->luck;
        } else if (k < 3) {
            r = ((EnemyParam *)actor->data)->luck;
        }
    }
    return r;
}
}
