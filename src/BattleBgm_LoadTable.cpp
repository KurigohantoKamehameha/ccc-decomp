#include "game/battle_bgm_funcs.h"
#include "game/file_funcs.h"

extern "C" int g_BattleBgmPath;
extern "C" char g_BattleBgmTableSize[];
extern "C" int g_BattleBgmTable;

int BattleBgm_LoadTable(void)
{
    int result = (int)File_Load((const char *)g_BattleBgmPath, 0, (int *)(&g_BattleBgmTableSize), -1, 0, 0);
    g_BattleBgmTable = result;
    return 1;
}
