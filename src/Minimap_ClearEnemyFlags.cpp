#include "game/minimap_funcs.h"

extern "C" char g_EnemyFlags[];
extern "C" void MinimapFlags_Clear(void *);

void Minimap_ClearEnemyFlags(void)
{
    MinimapFlags_Clear(g_EnemyFlags);
}
