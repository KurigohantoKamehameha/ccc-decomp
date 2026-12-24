#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" short Chara_GetEffectResist2(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ActorParams *)actor->data)->effectResist2;
            break;
        case 2:
            result = ((ActorParams *)actor->data)->f16;
            break;
        }
    }
    return result;
}
