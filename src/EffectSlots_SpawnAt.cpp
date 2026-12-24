#include "game/effect.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_system_funcs.h"

extern "C" {
void EffectSlots_SpawnAt(int key, Vec3 *v, int arg2, int arg3)
{
    Effect *o = EffectSystem_Create(key, 1);
    if (o)
        o->position = *v;
}
}
