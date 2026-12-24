#include "game/dungeon_hud_funcs.h"
#include "game/popup_dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void DungeonHud_ClearMessages(void *arg0)
{
    (*(int *)((char *)arg0 + 0x2694)) = 0;
    (*(int *)((char *)arg0 + 0x2698)) = 0;
    (*(int *)((char *)arg0 + 0x26A4)) = 0;
    (*(int *)((char *)arg0 + 0x269C)) = 0;
    (*(int *)((char *)arg0 + 0x26A8)) = 0;
    (*(int *)((char *)arg0 + 0x26AC)) = 0;
    (*(int *)((char *)arg0 + 0x2690)) = -1;
    PopupDialog_Close((PopupDialog *)(void *)((signed char *)arg0 + 0x14C0));
}

#ifdef __cplusplus
}
#endif
