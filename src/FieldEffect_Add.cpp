#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Add(int);

void FieldEffect_Add(int a)
{
    EffectSlots_Add(a);
}
