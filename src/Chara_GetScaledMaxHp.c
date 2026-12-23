#include "game/actor_params.h"
#include "game/actor.h"

extern int Chara_GetKind(Actor *);
extern int Save_GetDifficulty(void);
int Chara_GetScaledMaxHp(Actor *s)
{
    int result = -1;
    if (s->data) {
        switch (Chara_GetKind(s)) {
        case 1: {
            ActorParams *p = (ActorParams *)s->data;
            result = p->max;
            if (Save_GetDifficulty() == 2 && !(p->flags & 1)) {
                p->flags |= 1;
                result = (int)((float)result * 1.25f);
            }
            break;
        }
        case 2:
            result = ((ActorParams *)s->data)->max;
            break;
        }
    }
    return result;
}
