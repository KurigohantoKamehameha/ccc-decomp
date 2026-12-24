#include "game/save.h"
#include "game/layout.h"
#include "game/dungeon_select.h"
#include "game/game_flags.h"

extern "C" {
extern char DungeonSelect_vtable[1], D_089BC778[1];
extern void *g_RootTask;
void Task_Ctor(struct DungeonSelect *, int);
void Layout_Init(Layout *);
void DungeonSelectState_Ctor(void *);
void Layout_Ctor(Layout *);
void PopupDialog_Ctor(void *);
void FadeRect_Ctor(void *, unsigned int, int, int, void *);
void FieldUi_Disable(int);
void Field_RunScript(int);
void GameState_Set(int);
void Task_AddChild(void *, struct DungeonSelect *);
void Task_SetPriority(struct DungeonSelect *, int);
void DungeonSelect_SetState(void *, char *, void *);

struct DungeonSelect *DungeonSelect_Ctor(struct DungeonSelect *o)
{
    Task_Ctor(o, 0);
    o->vtable = DungeonSelect_vtable;
    Layout_Init(&o->background);
    Layout_Init(&o->main);
    DungeonSelectState_Ctor(o->state);
    Layout_Ctor(&o->popup);
    PopupDialog_Ctor(o->dialog);
    FadeRect_Ctor(o->fade, 0xB2000000, 10, 0, 0);
    o->data = 0;
    o->scrollX = 0.0f;
    o->scrollY = 0.0f;
    o->entries = 0;
    o->entryCount = 0;
    o->requestArea = -1;
    o->requestEntry = 0;
    o->chapter = -1;
    g_GameState.flags |= GAME_SCREEN_OPEN;
    FieldUi_Disable(0);
    Field_RunScript(2);
    GameState_Set(1);
    Task_AddChild(g_RootTask, o);
    Task_SetPriority(o, 7);
    DungeonSelect_SetState(o->state, D_089BC778, 0);
    return o;
}
}
