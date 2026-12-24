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

DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect)
{
    Task_Ctor(dungeonSelect, 0);
    dungeonSelect->vtable = DungeonSelect_vtable;
    Layout_Init(&dungeonSelect->background);
    Layout_Init(&dungeonSelect->main);
    DungeonSelectState_Ctor(dungeonSelect->state);
    Layout_Ctor(&dungeonSelect->popup);
    PopupDialog_Ctor(dungeonSelect->dialog);
    FadeRect_Ctor(dungeonSelect->fade, 0xB2000000, 10, 0, 0);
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
    Task_AddChild(g_RootTask, dungeonSelect);
    Task_SetPriority(dungeonSelect, 7);
    DungeonSelect_SetState(dungeonSelect->state, D_089BC778, 0);
    return dungeonSelect;
}
}
