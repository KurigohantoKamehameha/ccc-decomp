#include "game/funcs.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/dungeon_hud_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Event_IsActive(void);

void DungeonHud_DrawMessage(DungeonHud *dungeonHud)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) && ((*(int *)((char *)dungeonHud + 0x26A4)) != 0) &&
        (Event_IsActive() == 0)) {
        PopupDialog_Draw(((void *)((signed char *)dungeonHud + 0x14C0)));
    }
}

#ifdef __cplusplus
}
#endif
