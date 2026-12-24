#include "game/dungeon_select_funcs.h"

extern "C" int g_DungeonSelect;

int DungeonSelect_Get(void)
{
    return g_DungeonSelect;
}
