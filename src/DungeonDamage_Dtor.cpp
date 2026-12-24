#include "game/dungeon_damage.h"
#include "game/dungeon_damage_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/dungeon_damage_globals.h"

void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int f)
{
    if (dungeonDamage) {
        dungeonDamage->vtable = DungeonDamage_vtable;
        Task_Dtor((Task *)dungeonDamage, 0);
        if (f & 1)
            Mem_Free(dungeonDamage);
    }
}
