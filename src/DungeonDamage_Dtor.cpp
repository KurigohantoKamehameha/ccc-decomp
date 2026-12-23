#include "game/funcs.h"
#include "game/dungeon_damage.h"
extern "C" char DungeonDamage_vtable[1];
extern "C" void DungeonDamage_Dtor(struct DungeonDamage *t, int f){ if (t) { t->vtable = DungeonDamage_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
