#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_log_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
extern void *g_DungeonHud, *g_Sound;

void DungeonHud_ClearAllMessages(void)
{
    if (g_DungeonHud) {
        DungeonLog_Clear((DungeonHud *)g_DungeonHud);
        DungeonHud_ClearMessages(g_DungeonHud);
        Sound_StopVoice((Sound *)g_Sound, 1, 0);
    }
}
}
