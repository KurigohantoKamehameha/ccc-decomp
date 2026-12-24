#include "game/funcs.h"
extern "C" {
#include "game/layout.h"
extern "C" Layout *Layout_Init(Layout *);

struct Screen {
    char pad00[0x44];
    void *vtable;
    char pad48[8];
    Layout layout;
    Layout panel;
    char member110[0x30];
    char member140[0xC];
    char sequence[0x24];
    char display[0x130];
    int kind;
    int state;
    int entryCount;
    int finishCallback;
    int resumeArea;
    int resumeEntry;
    unsigned char f2B8;
    unsigned char f2B9;
    char member2BA[2];
};

extern char SaveMenu_vtable[1];
extern void *g_TaskList;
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
int SaveMenu_HasTwoEntries(Screen *);
void GameFlagGuard_Set(void *);

Screen *SaveMenu_Ctor(Screen *screen, int kind, int first, int second)
{
    List_Init(screen, 0);
    screen->vtable = SaveMenu_vtable;
    Layout_Init(&screen->layout);
    Layout_Ctor(&screen->panel);
    FadeRect_Ctor(screen->member110, 0xC0000000, 6, 0, 0);
    FileBuf_Ctor(screen->member140);
    SaveMenuState_Ctor(screen->sequence);
    PopupDialog_Ctor(screen->display);
    screen->kind = kind;
    screen->state = 1;
    screen->entryCount = 0;
    screen->finishCallback = 0;
    screen->resumeArea = first;
    screen->resumeEntry = second;
    screen->f2B8 = 0;
    screen->f2B9 = 1;
    GameFlagGuard_Ctor(screen->member2BA);
    List_PushBack((int)(g_TaskList), (int)(screen));
    Task_SetPriority(screen, 7);
    PopupDialog_SetNoPause(screen->display, 1);
    PopupDialog_SetMode(screen->display, 4);
    PopupDialog_SetLayer(screen->display, 0);
    if (screen->kind == 6) {
        screen->state = 2;
        SaveMenu_SetState(screen->sequence, SaveMenu_Update_method, 0);
    } else {
        SaveMenu_SetState(screen->sequence, SaveMenu_LoadPack_method, 0);
    }
    if (screen->kind == 4) {
        Field_RunScript(2);
        GameState_Set(1);
    }
    if (SaveMenu_HasTwoEntries(screen)) screen->state = 0;
    GameFlagGuard_Set(screen->member2BA);
    return screen;
}
}
