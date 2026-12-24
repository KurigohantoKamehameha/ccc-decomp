#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Spawn(int);

int FieldEffect_Spawn(int a)
{
    return EffectSlots_Spawn(a);
}
