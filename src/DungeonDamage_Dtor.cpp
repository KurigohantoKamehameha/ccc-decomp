#include "game/funcs.h"
#include "game/dungeon_damage.h"
extern "C" char D_08A2CC80[1];
extern "C" void DungeonDamage_Dtor(struct DungeonDamage *t, int f){ if (t) { t->vtable = D_08A2CC80; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
