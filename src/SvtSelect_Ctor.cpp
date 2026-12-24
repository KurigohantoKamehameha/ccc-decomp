#include "game/screen_state.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/game_flags.h"
#include "game/popup_dialog_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/svt_select_globals.h"

extern "C" {
extern const ScreenStateFunc SvtSelect_LoadAssets_method;
extern void SvtSelectState_Ctor(void *);

SvtSelect *SvtSelect_Ctor(SvtSelect *select)
{
    Task_Ctor((Task *)select, 0);
    select->vtable = &SvtSelect_vtable;
    Layout_Init(&select->layout);
    SvtSelectState_Ctor(((char *)&select->state));
    FileBuf_Ctor(&select->text);
    PopupDialog_Ctor(&select->dialog);
    Task_AddChild((Task *)g_RootTask, (Task *)select);
    Task_SetPriority((Task *)select, 7);
    SvtSelect_SetState(&select->state, SvtSelect_LoadAssets_method, 0);
    g_GameState.flags |= GAME_SCREEN_OPEN;
    return select;
}
}
