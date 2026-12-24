#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_PushLog(int p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Push((DungeonHud *)g_DungeonHud, p0, (const char *)p1, p2, p3, p4, p2, p3);
    return;
}
