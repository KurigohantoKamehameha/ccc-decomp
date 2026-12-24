#include "game/effect.h"

extern "C" {
Effect *EffectSystem_Create(int, int);

void EffectSlots_SpawnAt(int key, Vec3 *v, int arg2, int arg3)
{
    Effect *o = EffectSystem_Create(key, 1);
    if (o)
        o->position = *v;
}
}
