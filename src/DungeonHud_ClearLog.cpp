#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/sound_funcs.h"

extern "C" int g_DungeonHud;
extern "C" int g_Sound;

void DungeonHud_ClearLog(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Clear((DungeonHud *)g_DungeonHud);
    Sound_StopVoice((Sound *)g_Sound, 0x1, 0);
    return;
}
