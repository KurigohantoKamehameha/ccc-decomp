#include "game/field_effect_funcs.h"

extern "C" int EffectSlots_RemoveFinished();

void FieldEffect_RemoveFinished(void)
{
    EffectSlots_RemoveFinished();
}
