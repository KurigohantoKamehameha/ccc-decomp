#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_GetByActor(int, int);

int FieldEffect_GetByActor(int a, int b)
{
    return EffectSlots_GetByActor(a, b);
}
