#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_GetById(int, int);

int FieldEffect_GetById(int a, int b)
{
    return EffectSlots_GetById(a, b);
}
