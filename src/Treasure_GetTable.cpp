#include "game/treasure_funcs.h"

extern "C" int g_TreasureTable;

int Treasure_GetTable(void)
{
    return g_TreasureTable;
}
