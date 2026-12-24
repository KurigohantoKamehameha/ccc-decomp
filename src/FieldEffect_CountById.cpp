#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_CountById(int);

int FieldEffect_CountById(int a)
{
    return EffectSlots_CountById(a);
}
