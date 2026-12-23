#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetStrength(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ActorParams *)actor->data)->f58;
            break;
        case 2:
            result = ((ActorParams *)actor->data)->f6;
            break;
        }
    }
    return result;
}
