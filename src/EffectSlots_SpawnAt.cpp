#include "game/effect.h"

extern "C" {
Effect *EffectSystem_Create(int, int);

void EffectSlots_SpawnAt(int key, struct Vec3 *v)
{
    Effect *o = EffectSystem_Create(key, 1);
    if (o)
        o->position = *v;
}
}
