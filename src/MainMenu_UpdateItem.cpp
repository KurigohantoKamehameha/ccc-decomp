#include "game/layout.h"
#include "game/main_menu.h"

extern "C" {
struct G {
    char p[0x48];
    int f48;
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
void MainMenuItemPage_Enter(void *);
void MainMenuItemPage_Leave(void *);
void ItemMenu_Open(void);
int ItemMenu_IsReady(void);
void ItemMenu_Start(void);
int ItemMenu_IsDone(void);

void MainMenu_UpdateItem(struct MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 4;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuItemPage_Enter(menu->itemPage);
        MainMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        ItemMenu_Open();
        MainMenu_PlayLeave(menu);
        MainMenu_SetPhase(((char *)&menu->state), 2);
        break;
    case 2:
        if (ItemMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            ItemMenu_Start();
            MainMenu_SetPhase(((char *)&menu->state), 3);
        }
        break;
    case 3:
        if (ItemMenu_IsDone() == 1)
            MainMenu_SetPhase(((char *)&menu->state), 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(((char *)&menu->state), 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu) == 1)
            MainMenu_SetPhase(((char *)&menu->state), 6);
        break;
    case 6:
        MainMenu_SetState(((char *)&menu->state), MainMenu_UpdateMain_method, 0);
        MainMenuItemPage_Leave(menu->itemPage);
        break;
    }
    MainMenu_UpdateLayout(((char *)&menu->mainLayout));
}
}
