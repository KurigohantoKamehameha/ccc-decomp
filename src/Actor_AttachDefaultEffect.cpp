#include "game/actor_funcs.h"
#include "game/field_effect_funcs.h"

void Actor_AttachDefaultEffect(Actor *actor, int id, int variant)
{
    if (id == 0x98 && variant == 3)
        actor->fx = FieldEffect_Attach(actor, 0x2032320, 0xD, 4, -1.0f);
}
