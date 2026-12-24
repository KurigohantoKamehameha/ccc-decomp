#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/game_flags.h"

extern "C" {
extern int SvtSelect_LoadAssets_method;
extern void *g_RootTask;
extern int SvtSelect_vtable;
extern void SvtSelectState_Ctor(void *);
extern void PopupDialog_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void SvtSelect_SetState(void *, void *, int);

SvtSelect *SvtSelect_Ctor(SvtSelect *select)
{
    Task_Ctor(select, 0);
    select->vtable = &SvtSelect_vtable;
    Layout_Init(&select->layout);
    SvtSelectState_Ctor(((char *)&select->state));
    FileBuf_Ctor(((char *)&select->text));
    PopupDialog_Ctor(((char *)&select->dialog));
    Task_AddChild((int)g_RootTask, (int)select);
    Task_SetPriority(select, 7);
    SvtSelect_SetState(((char *)&select->state), &SvtSelect_LoadAssets_method, 0);
    g_GameState.flags |= GAME_SCREEN_OPEN;
    return select;
}
}
