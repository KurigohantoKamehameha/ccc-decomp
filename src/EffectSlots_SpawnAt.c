#include "game/vec.h"

struct O { char p[0x108]; struct Vec3 pos; };
struct O *EffectSystem_Create(int, int);
void EffectSlots_SpawnAt(int key, struct Vec3 *v){ struct O *o = EffectSystem_Create(key, 1); if (o) o->pos = *v; }
