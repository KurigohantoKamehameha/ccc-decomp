#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetAgility(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ActorParams *)actor->data)->f60;
            break;
        case 2:
            result = ((ActorParams *)actor->data)->fA;
            break;
        }
    }
    return result;
}
