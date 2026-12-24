#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Clear();

void FieldEffect_Clear(void)
{
    EffectSlots_Clear();
}
