#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/sound_funcs.h"
#include "game/dungeon_hud_globals.h"
#include "game/sound_globals.h"

void DungeonHud_ClearLog(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Clear((DungeonHud *)g_DungeonHud);
    Sound_StopVoice((Sound *)g_Sound, 0x1, 0);
    return;
}
