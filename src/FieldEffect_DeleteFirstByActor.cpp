#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_DeleteFirstByActor(int, int);

void FieldEffect_DeleteFirstByActor(int a, int b)
{
    EffectSlots_DeleteFirstByActor(a, b);
}
