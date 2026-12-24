#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteByTarget(int);

void FieldEffect_DeleteByTarget(int a)
{
    EffectSlots_DeleteByTarget(a);
}
