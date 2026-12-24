#include "game/screen_state.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/dungeon_select.h"
#include "game/game_flags.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_state_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/dungeon_select_globals.h"

extern "C" {
extern const ScreenStateFunc D_089BC778;

DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect)
{
    Task_Ctor((Task *)dungeonSelect, 0);
    dungeonSelect->vtable = DungeonSelect_vtable;
    Layout_Init(&dungeonSelect->background);
    Layout_Init(&dungeonSelect->main);
    DungeonSelectState_Ctor(dungeonSelect->state);
    Layout_Ctor(&dungeonSelect->popup);
    PopupDialog_Ctor((PopupDialog *)dungeonSelect->dialog);
    FadeRect_Ctor((FadeRect *)dungeonSelect->fade, 0xB2000000, 10, 0, 0);
    dungeonSelect->data = 0;
    dungeonSelect->scrollX = 0.0f;
    dungeonSelect->scrollY = 0.0f;
    dungeonSelect->entries = 0;
    dungeonSelect->entryCount = 0;
    dungeonSelect->requestArea = -1;
    dungeonSelect->requestEntry = 0;
    dungeonSelect->chapter = -1;
    g_GameState.flags |= GAME_SCREEN_OPEN;
    FieldUi_Disable(0);
    Field_RunScript(2);
    GameState_Set(1);
    Task_AddChild((Task *)g_RootTask, (Task *)dungeonSelect);
    Task_SetPriority((Task *)dungeonSelect, 7);
    DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC778, 0);
    return dungeonSelect;
}
}
