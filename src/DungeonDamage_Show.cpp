#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_damage_globals.h"

void DungeonDamage_Show(Vec3WA *p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonDamage == 0) {
        return;
    }
    DungeonDamage_Add((DungeonDamage *)g_DungeonDamage, p0, p1, p2, p3, p4, p2, p3);
    return;
}
