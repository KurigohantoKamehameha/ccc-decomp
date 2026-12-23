#include "game/actor_params.h"
#include "game/actor.h"

extern int Chara_GetKind(Actor *);
float Chara_GetHpPercent(Actor *s)
{
    float ratio = 0.0f;
    if (s->data) {
        switch (Chara_GetKind(s)) {
        case 1:
            ratio = ((float)((ActorParams *)s->data)->current / (float)((ActorParams *)s->data)->max) * 100.0f;
            break;
        case 2:
            ratio = ((float)((ActorParams *)s->data)->current / (float)((ActorParams *)s->data)->max) * 100.0f;
            break;
        }
    }
    return ratio;
}
