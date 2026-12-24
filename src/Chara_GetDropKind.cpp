#include "game/actor_params.h"
#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);

extern "C" int Chara_GetDropKind(Actor *actor, int alternate)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ActorParams *params = (ActorParams *)actor->data;
            if (!alternate) result = params->f32;
            else result = params->f38;
            break;
        }
        case 2: {
            ActorParams *params = (ActorParams *)actor->data;
            if (!alternate) result = params->f22;
            else result = params->effectResist3;
            break;
        }
        }
    }
    return result;
}
