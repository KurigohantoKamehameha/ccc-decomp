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
void MainMenuSgPage_Enter(void *);
void MainMenuSgPage_Leave(void *);
int Sg_Open(int, int);
int Sg_IsReady(void);
void Sg_Start(void);
int Sg_IsDone(void);

void MainMenu_UpdateSg(struct MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 2;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSgPage_Enter(&menu->sgPage);
        MainMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (Sg_Open(0, 9) == 1) {
            MainMenu_PlayLeave(menu);
            MainMenu_SetPhase(((char *)&menu->state), 2);
        } else
            MainMenu_SetPhase(((char *)&menu->state), 6);
        break;
    case 2:
        if (Sg_IsReady() && MainMenu_IsLeaveDone(menu)) {
            Sg_Start();
            MainMenu_SetPhase(((char *)&menu->state), 3);
        }
        break;
    case 3:
        if (Sg_IsDone() == 1)
            MainMenu_SetPhase(((char *)&menu->state), 4);
        break;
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
        MainMenuSgPage_Leave(&menu->sgPage);
        break;
    }
    MainMenu_UpdateLayout(((char *)&menu->mainLayout));
}
}
