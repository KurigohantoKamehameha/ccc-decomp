#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteEventEffects();

int FieldEffect_DeleteEventEffects(void)
{
    return EffectSlots_DeleteEventEffects();
}
