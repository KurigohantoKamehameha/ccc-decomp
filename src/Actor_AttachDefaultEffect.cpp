#include "game/actor.h"

extern "C" int FieldEffect_Attach(Actor *, int, int, int, float);

extern "C" void Actor_AttachDefaultEffect(Actor *actor, int id, int variant)
{
    if (id == 0x98 && variant == 3)
        actor->fx = FieldEffect_Attach(actor, 0x2032320, 0xD, 4, -1.0f);
}
