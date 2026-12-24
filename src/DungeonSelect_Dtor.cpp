#include "game/save.h"
#include "game/dungeon_select.h"
#include "game/layout.h"
#include "game/game_flags.h"

extern "C" {
extern char DungeonSelect_vtable[1];
void Field_RequestArea(int, int);
void FieldUi_Enable(void);
void Field_RunScript(int);
void GameState_Set(int);
void FadeRect_Dtor(void *, int);
void PopupDialog_Dtor(void *, int);
void Layout_Dtor(Layout *, int);
void DungeonSelectState_Dtor(void *, int);
void Layout_Delete(Layout *, int);
void Task_Dtor(void *, int);
void Mem_Free(void *);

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
        PopupDialog_Dtor(dungeonSelect->dialog, 2);
        Layout_Dtor(&dungeonSelect->popup, 2);
        DungeonSelectState_Dtor(dungeonSelect->state, 2);
        Layout_Delete(&dungeonSelect->main, 2);
        Layout_Delete(&dungeonSelect->background, 2);
        Task_Dtor(dungeonSelect, 0);
        if (flag & 1)
            Mem_Free(dungeonSelect);
    }
}
}
