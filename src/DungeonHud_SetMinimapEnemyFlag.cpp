#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/minimap_funcs.h"

void DungeonHud_SetMinimapEnemyFlag(DungeonHud *dungeonHud, int a, unsigned char b)
{
    Minimap_SetEnemyFlag((int)&dungeonHud->minimapFlags, a, b);
}
