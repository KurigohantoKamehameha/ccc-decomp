#include "game/addr.h"
#include "game/battle_bgm.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_bgm_globals.h"
#include "game/file_funcs.h"

extern "C" {
extern int g_BattleBgmPath;
}

int BattleBgm_LoadTable(void)
{
    Addr result = (Addr)File_Load((const char *)AS_POINTER(g_BattleBgmPath), 0, (int *)&g_BattleBgmTableSize, -1, 0, 0);
    g_BattleBgmTable = (BattleBgmEntry *)result;
    return 1;
}

void BattleBgm_FreeTable(void)
{
    if (g_BattleBgmTable == 0) {
        return;
    }
    File_Free(g_BattleBgmTable);
    g_BattleBgmTable = 0;
}

inline int IsSame(int a, int b)
{
    int same = 0;
    if (a == b)
        same = 1;
    return same;
}

int BattleBgm_Find(int first, int second, int third)
{
    BattleBgmEntry *entry = g_BattleBgmTable;
    if (!entry)
        return -1;
    int x = 1, y = 1, z = 1;
    long long bytesLeft = g_BattleBgmTableSize;
    if (bytesLeft > 0) {
        int entryFirst = entry->a, entrySecond = entry->b, entryThird = entry->c;
        for (;;) {
            x = 1;
            if (entryFirst >= 0)
                x = IsSame(entryFirst, first);
            y = 1;
            if (entrySecond >= 0)
                y = IsSame(entrySecond, second);
            z = 1;
            if (entryThird >= 0)
                z = IsSame(entryThird, third);
            if (x && y && z)
                return entry->value;
            bytesLeft -= 16;
            if (bytesLeft < 16)
                break;
            entry++;
            entryFirst = entry->a;
            entrySecond = entry->b;
            entryThird = entry->c;
        }
        return -1;
    }
    return -1;
}
