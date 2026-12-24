#include "game/effect_slots_funcs.h"
#include "game/field_effect_funcs.h"

int FieldEffect_Attach(Actor *actor, int b, int c, int d, float arg4)
{
    return (int)EffectSlots_Attach((int)actor, b, c, d, arg4);
}
