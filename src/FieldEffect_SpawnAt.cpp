#include "game/effect_slots_funcs.h"
#include "game/field_effect_funcs.h"

void FieldEffect_SpawnAt(int a, Vec3WA *b)
{
    EffectSlots_SpawnAt(a, (Vec3 *)b);
}
