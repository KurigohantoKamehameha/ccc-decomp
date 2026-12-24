#include "game/funcs.h"
extern "C" int g_BattleBgmTable;

extern "C" void BattleBgm_FreeTable(void)
{
    if (g_BattleBgmTable == 0) {
        return;
    }
    File_Free(g_BattleBgmTable);
    g_BattleBgmTable = 0;
}
