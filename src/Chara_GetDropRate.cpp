#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" short Chara_GetDropRate(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ActorParams *)actor->data)->f40;
            break;
        case 2:
            result = ((ActorParams *)actor->data)->f30;
            break;
        }
    }
    return result;
}
