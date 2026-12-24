#include "game/funcs.h"
extern "C" int g_TreasureTable;

extern "C" void Treasure_Release(void)
{
    if (g_TreasureTable == 0) {
        return;
    }
    File_Free(g_TreasureTable);
    g_TreasureTable = 0;
    return;
}
