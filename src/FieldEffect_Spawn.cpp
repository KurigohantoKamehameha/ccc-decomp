#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_Spawn(int);

void FieldEffect_Spawn(int a)
{
    EffectSlots_Spawn(a);
}
