#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteEventEffects();

void FieldEffect_DeleteEventEffects(void)
{
    EffectSlots_DeleteEventEffects();
}
