#include "game/save.h"
#include "game/dungeon_select.h"
#include "game/layout.h"
#include "game/game_flags.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_state_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/dungeon_select_globals.h"

extern "C" {
void Layout_Dtor(Layout *, int);

void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag)
{
    if (dungeonSelect) {
        dungeonSelect->vtable = DungeonSelect_vtable;
        if (dungeonSelect->requestArea >= 0)
            Field_RequestArea(dungeonSelect->requestArea, dungeonSelect->requestEntry);
        else {
            FieldUi_Enable();
            Field_RunScript(1);
        }
        GameState_Set(0);
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        FadeRect_Dtor(dungeonSelect->fade, 2);
        PopupDialog_Dtor((PopupDialog *)dungeonSelect->dialog, 2);
        Layout_Dtor(&dungeonSelect->popup, 2);
        DungeonSelectState_Dtor(dungeonSelect->state, 2);
        Layout_Delete(&dungeonSelect->main, 2);
        Layout_Delete(&dungeonSelect->background, 2);
        Task_Dtor((Task *)dungeonSelect, 0);
        if (flag & 1)
            Mem_Free(dungeonSelect);
    }
}
}
