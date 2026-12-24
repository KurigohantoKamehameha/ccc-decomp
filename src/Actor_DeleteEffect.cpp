#include "game/actor_funcs.h"
#include "game/field_effect_funcs.h"

void Actor_DeleteEffect(Actor *actor)
{
    if (actor->fx == 0) {
        return;
    }
    FieldEffect_Delete(actor->fx);
    actor->fx = 0;
}
