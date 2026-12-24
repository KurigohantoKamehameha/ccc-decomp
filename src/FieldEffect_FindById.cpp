#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_FindById(int);

int FieldEffect_FindById(int a)
{
    return EffectSlots_FindById(a);
}
