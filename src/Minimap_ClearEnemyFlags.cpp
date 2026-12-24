#include "game/minimap_funcs.h"
#include "game/minimap_globals.h"

extern "C" void MinimapFlags_Clear(void *);

void Minimap_ClearEnemyFlags(void)
{
    MinimapFlags_Clear(((char *)&g_EnemyFlags));
}
