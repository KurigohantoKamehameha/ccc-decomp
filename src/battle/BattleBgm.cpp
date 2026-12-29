#include "game/battle_bgm.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_bgm_globals.h"
#include "game/file_funcs.h"

extern "C" {
extern int g_BattleBgmPath;
}

int BattleBgm_LoadTable(void)
{
    int result = (int)File_Load((const char *)g_BattleBgmPath, 0, (int *)(&g_BattleBgmTableSize), -1, 0, 0);
    g_BattleBgmTable = (BattleBgmEntry *)result;
    return 1;
}

void BattleBgm_FreeTable(void)
{
    if (g_BattleBgmTable == 0) {
        return;
    }
    File_Free((void *)g_BattleBgmTable);
    g_BattleBgmTable = 0;
}

inline int E2(int a, int b)
{
    int r = 0;
    if (a == b)
        r = 1;
    return r;
}

int BattleBgm_Find(int pa, int pb, int pc)
{
    BattleBgmEntry *entry = (BattleBgmEntry *)g_BattleBgmTable;
    if (!entry)
        return -1;
    int x = 1, y = 1, z = 1;
    long long n = g_BattleBgmTableSize;
    if (n > 0) {
        int h1 = entry->a, h2 = entry->b, h3 = entry->c;
        for (;;) {
            x = 1;
            if (h1 >= 0)
                x = E2(h1, pa);
            y = 1;
            if (h2 >= 0)
                y = E2(h2, pb);
            z = 1;
            if (h3 >= 0)
                z = E2(h3, pc);
            if (x && y && z)
                return entry->value;
            n -= 16;
            if (n < 16)
                break;
            entry++;
            h1 = entry->a;
            h2 = entry->b;
            h3 = entry->c;
        }
        return -1;
    }
    return -1;
}
