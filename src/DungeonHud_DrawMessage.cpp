#include "game/funcs.h"
#include "game/save.h"
#include "game/game_flags.h"

#ifdef __cplusplus
extern "C" {
#endif
int Event_IsActive(void);

void DungeonHud_DrawMessage(void *arg0)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) && ((*(int *)((char *)arg0 + 0x26A4)) != 0) &&
        (Event_IsActive() == 0)) {
        PopupDialog_Draw(((void *)((signed char *)arg0 + 0x14C0)));
    }
}

#ifdef __cplusplus
}
#endif
