#include "game/actor.h"

extern "C" int FieldEffect_Delete(int);
extern "C" void Actor_DeleteEffect(Actor *actor)
{
    if (actor->fx == 0) {
        return;
    }
    FieldEffect_Delete(actor->fx);
    actor->fx = 0;
}
