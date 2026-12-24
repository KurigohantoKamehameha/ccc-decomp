#include "game/dungeon_hud.h"

extern "C" void Minimap_SetEnemyFlag(void *, int, unsigned char);

extern "C" void DungeonHud_SetMinimapEnemyFlag(DungeonHud *dungeonHud, int a, unsigned char b)
{
    Minimap_SetEnemyFlag(&dungeonHud->minimapFlags, a, b);
}
