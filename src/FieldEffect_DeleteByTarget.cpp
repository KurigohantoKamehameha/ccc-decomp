#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteByTarget(int);

int FieldEffect_DeleteByTarget(int a)
{
    return EffectSlots_DeleteByTarget(a);
}
