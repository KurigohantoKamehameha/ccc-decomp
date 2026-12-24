#include "game/actor_params.h"
#include "game/actor.h"

extern "C" {
extern int Chara_GetKind(Actor *);
extern int Save_GetDifficulty(void);

int Chara_GetScaledMaxHp(Actor *actor, int arg1)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ServantParam *p = (ServantParam *)actor->data;
            result = p->maxHp;
            if (Save_GetDifficulty() == 2 && !(p->flags & 1)) {
                p->flags |= 1;
                result = (int)((float)result * 1.25f);
            }
            break;
        }
        case 2:
            result = ((EnemyParam *)actor->data)->maxHp;
            break;
        }
    }
    return result;
}
}
