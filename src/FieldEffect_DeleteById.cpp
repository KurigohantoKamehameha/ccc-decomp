#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteById(int);

void FieldEffect_DeleteById(int a)
{
    EffectSlots_DeleteById(a);
}
