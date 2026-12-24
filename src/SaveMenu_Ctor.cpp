#include "game/funcs.h"
extern "C" {
#include "game/layout.h"
#include "game/save_menu.h"
extern "C" Layout *Layout_Init(Layout *);

extern char SaveMenu_vtable[1];
extern void *g_RootTask;
extern char SaveMenu_Update_method[1];
extern char SaveMenu_LoadPack_method[1];
void Layout_Ctor(Layout *);
void FadeRect_Ctor(void *, unsigned int, int, int, int);
void FileBuf_Ctor(void *);
void SaveMenuState_Ctor(void *);
void PopupDialog_Ctor(void *);
void GameFlagGuard_Ctor(void *);
void Task_SetPriority(void *, int);
void PopupDialog_SetNoPause(void *, int);
void PopupDialog_SetMode(void *, int);
void PopupDialog_SetLayer(void *, int);
void SaveMenu_SetState(void *, void *, int);
void Field_RunScript(int);
void GameState_Set(int);
int SaveMenu_HasTwoEntries(SaveMenu *);
void GameFlagGuard_Set(void *);

SaveMenu *SaveMenu_Ctor(SaveMenu *screen, int kind, int first, int second)
{
    Task_Ctor(screen, 0);
    screen->vtable = SaveMenu_vtable;
    Layout_Init(&screen->layout);
    Layout_Ctor(&screen->indicator);
    FadeRect_Ctor(&screen->fade, 0xC0000000, 6, 0, 0);
    FileBuf_Ctor(&screen->text);
    SaveMenuState_Ctor(&screen->state);
    PopupDialog_Ctor(&screen->dialog);
    screen->mode = kind;
    screen->view = 1;
    screen->entryCount = 0;
    screen->finishCallback = 0;
    screen->resumeArea = first;
    screen->resumeEntry = second;
    screen->finished = 0;
    screen->resetsState = 1;
    GameFlagGuard_Ctor(screen->flagGuard);
    Task_AddChild((int)(g_RootTask), (int)(screen));
    Task_SetPriority(screen, 7);
    PopupDialog_SetNoPause(&screen->dialog, 1);
    PopupDialog_SetMode(&screen->dialog, 4);
    PopupDialog_SetLayer(&screen->dialog, 0);
    if (screen->mode == 6) {
        screen->view = 2;
        SaveMenu_SetState(&screen->state, SaveMenu_Update_method, 0);
    } else {
        SaveMenu_SetState(&screen->state, SaveMenu_LoadPack_method, 0);
    }
    if (screen->mode == 4) {
        Field_RunScript(2);
        GameState_Set(1);
    }
    if (SaveMenu_HasTwoEntries(screen))
        screen->view = 0;
    GameFlagGuard_Set(screen->flagGuard);
    return screen;
}
}
