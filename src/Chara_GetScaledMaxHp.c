#include "game/actor_params.h"
#include "game/actor.h"

extern int Chara_GetKind(Actor *);
extern int Save_GetDifficulty(void);
int Chara_GetScaledMaxHp(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ActorParams *p = (ActorParams *)actor->data;
            result = p->max;
            if (Save_GetDifficulty() == 2 && !(p->flags & 1)) {
                p->flags |= 1;
                result = (int)((float)result * 1.25f);
            }
            break;
        }
        case 2:
            result = ((ActorParams *)actor->data)->max;
            break;
        }
    }
    return result;
}
