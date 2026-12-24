#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetDropId(Actor *actor, int alternate)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ActorParams *params = (ActorParams *)actor->data;
            if (!alternate) result = params->f34;
            else result = params->f3A;
            break;
        }
        case 2: {
            ActorParams *params = (ActorParams *)actor->data;
            if (!alternate) result = params->ailmentResist;
            else result = params->effectResist4;
            break;
        }
        }
    }
    return result;
}
