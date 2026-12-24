#include "game/file_funcs.h"
#include "game/treasure_funcs.h"
#include "game/treasure_globals.h"

int Treasure_Load(int p0)
{
    int r0 = (int)File_Load((const char *)p0, 0, 0, -1, 0, 0);
    g_TreasureTable = (TreasureEntry *)r0;
    return r0;
}
