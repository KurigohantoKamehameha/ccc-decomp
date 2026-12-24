#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_SetEnemyFlag(int a, unsigned char b)
{
    if (g_DungeonHud)
        DungeonHud_SetMinimapEnemyFlag((DungeonHud *)g_DungeonHud, a, b);
}
