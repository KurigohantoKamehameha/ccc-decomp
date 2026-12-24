#include "game/battle_bgm_funcs.h"
#include "game/file_funcs.h"
#include "game/battle_bgm_globals.h"

void BattleBgm_FreeTable(void)
{
    if (g_BattleBgmTable == 0) {
        return;
    }
    File_Free((void *)g_BattleBgmTable);
    g_BattleBgmTable = 0;
}
