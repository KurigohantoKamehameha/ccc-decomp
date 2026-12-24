#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Delete(int);

int FieldEffect_Delete(int a)
{
    return EffectSlots_Delete(a);
}
