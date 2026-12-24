#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Delete(int);

void FieldEffect_Delete(int a)
{
    EffectSlots_Delete(a);
}
