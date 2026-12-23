#include "game/vec.h"

struct O { char p[0x108]; struct Vec3 pos; };
struct O *func_089566C4(int, int);
void EffectSlots_SpawnAt(int key, struct Vec3 *v){ struct O *o = func_089566C4(key, 1); if (o) o->pos = *v; }
