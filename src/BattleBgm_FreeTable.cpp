#include "game/battle_bgm_funcs.h"
#include "game/file_funcs.h"

extern "C" int g_BattleBgmTable;

void BattleBgm_FreeTable(void)
{
    if (g_BattleBgmTable == 0) {
        return;
    }
    File_Free((void *)g_BattleBgmTable);
    g_BattleBgmTable = 0;
}
