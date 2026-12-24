#include "game/file_funcs.h"
#include "game/treasure_funcs.h"
#include "game/treasure_globals.h"

void Treasure_Release(void)
{
    if (g_TreasureTable == 0) {
        return;
    }
    File_Free((void *)g_TreasureTable);
    g_TreasureTable = 0;
    return;
}
