#include "game/layout.h"
#include "game/main_menu.h"

extern "C" {
struct G {
    char p[0x48];
    int saveDialog;
};

extern char MainMenu_UpdateMain_method[1];
extern struct G *g_SystemDialog;
void MainMenu_SetParam(void *, MainMenuParams *);
void MainMenu_SetPhase(void *, int);
void MainMenu_PlayLeave(struct MainMenu *);
int MainMenu_IsLeaveDone(struct MainMenu *);
void MainMenu_PlayReturn(struct MainMenu *);
int MainMenu_IsReturnDone(struct MainMenu *);
void MainMenu_SetState(void *, char *, int);
void Layout_Update(Layout *);
void MainMenu_UpdateLayout(void *);
void MainMenuSavePage_Enter(void *);
void MainMenuSavePage_Leave(void *);
void SaveMenu_Open(int, int, int);
int SaveMenu_IsReady(void);
void SaveMenu_Start(void);
int SaveMenu_IsDone(void);

void MainMenu_UpdateSave(struct MainMenu *menu)
{
    MainMenuParams p;
    if (!g_SystemDialog)
        MainMenu_SetPhase(((char *)&menu->state), 6);
    else if (!g_SystemDialog->saveDialog)
        MainMenu_SetPhase(((char *)&menu->state), 6);
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 5;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSavePage_Enter(menu->savePage);
        MainMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        SaveMenu_Open(0, -1, -1);
        MainMenu_PlayLeave(menu);
        MainMenu_SetPhase(((char *)&menu->state), 2);
        break;
    case 2:
        if (SaveMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            SaveMenu_Start();
            MainMenu_SetPhase(((char *)&menu->state), 3);
        }
        break;
    case 3: {
        int r = SaveMenu_IsDone();
        if (r == 1)
            MainMenu_SetPhase(((char *)&menu->state), 4);
        else if (menu->saveFinished == 1)
            MainMenu_SetPhase(((char *)&menu->state), 6);
    } break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(((char *)&menu->state), 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(((char *)&menu->state), 6);
        break;
    case 6:
        MainMenu_SetState(((char *)&menu->state), MainMenu_UpdateMain_method, 0);
        MainMenuSavePage_Leave(menu->savePage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}
}
