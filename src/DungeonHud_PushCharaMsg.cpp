#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_PushCharaMsg(int p0)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_PushCharaMsg((void *)g_DungeonHud, p0, p0);
    return;
}
