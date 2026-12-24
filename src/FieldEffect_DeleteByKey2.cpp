#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteByKey2(int);

void FieldEffect_DeleteByKey2(int a)
{
    EffectSlots_DeleteByKey2(a);
}
