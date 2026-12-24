#include "game/dungeon_next_funcs.h"

extern "C" int g_DungeonNext;

int DungeonNext_Get(void)
{
    return g_DungeonNext;
}
