#include "game/actor_params.h"
#include "game/actor.h"

extern int Chara_GetKind(Actor *);
float Chara_GetHpPercent(Actor *actor)
{
    float ratio = 0.0f;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            ratio = ((float)((ActorParams *)actor->data)->current / (float)((ActorParams *)actor->data)->max) * 100.0f;
            break;
        case 2:
            ratio = ((float)((ActorParams *)actor->data)->current / (float)((ActorParams *)actor->data)->max) * 100.0f;
            break;
        }
    }
    return ratio;
}
