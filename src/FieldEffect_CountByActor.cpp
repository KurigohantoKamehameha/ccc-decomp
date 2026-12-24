#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_CountByActor(int);

int FieldEffect_CountByActor(int a)
{
    return EffectSlots_CountByActor(a);
}
