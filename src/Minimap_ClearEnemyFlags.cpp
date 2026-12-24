#include "game/minimap_funcs.h"

extern "C" char g_EnemyFlags[];
extern "C" int MinimapFlags_Clear(void *);

int Minimap_ClearEnemyFlags(void)
{
    return MinimapFlags_Clear(g_EnemyFlags);
}
