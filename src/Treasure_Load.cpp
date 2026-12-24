#include "game/file_funcs.h"
#include "game/treasure_funcs.h"

extern "C" int g_TreasureTable;

int Treasure_Load(int p0)
{
    int r0 = (int)File_Load((const char *)p0, 0, 0, -1, 0, 0);
    g_TreasureTable = r0;
    return r0;
}
