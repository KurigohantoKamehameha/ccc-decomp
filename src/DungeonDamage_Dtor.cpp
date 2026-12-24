#include "game/funcs.h"
#include "game/dungeon_damage.h"
extern "C" char DungeonDamage_vtable[1];

extern "C" void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int f)
{
    if (dungeonDamage) {
        dungeonDamage->vtable = DungeonDamage_vtable;
        Task_Dtor(dungeonDamage, 0);
        if (f & 1)
            Mem_Free(dungeonDamage);
    }
}
