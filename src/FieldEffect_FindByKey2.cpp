#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_FindByKey2(int);

int FieldEffect_FindByKey2(int a)
{
    return EffectSlots_FindByKey2(a);
}
