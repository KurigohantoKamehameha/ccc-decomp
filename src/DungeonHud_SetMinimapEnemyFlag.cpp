#include "game/dungeon_hud.h"

extern "C" void Minimap_SetEnemyFlag(void *, int, unsigned char);

extern "C" void DungeonHud_SetMinimapEnemyFlag(struct DungeonHud *s, int a, unsigned char b)
{
    Minimap_SetEnemyFlag(&s->minimapFlags, a, b);
}
