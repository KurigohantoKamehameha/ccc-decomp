#include "game/layout.h"
#include "game/main_menu.h"

extern "C" {
struct P {
    int a;
    float b;
};

extern char MainMenu_UpdateMain_method[1];
void MainMenu_SetParam(void *, struct P *);
void MainMenuStatusPage_Enter(void *);
void MainMenu_SetPhase(void *, int);
void StatusMenu_Open(void);
void MainMenu_PlayLeave(struct MainMenu *);
int StatusMenu_IsReady(void);
int MainMenu_IsLeaveDone(struct MainMenu *);
void StatusMenu_Start(void);
int StatusMenu_IsDone(void);
void MainMenu_PlayReturn(struct MainMenu *);
int MainMenu_IsReturnDone(struct MainMenu *);
void MainMenu_SetState(void *, char *, int);
void MainMenuStatusPage_Leave(void *);
void Layout_Update(Layout *);

void MainMenu_UpdateStatus(struct MainMenu *menu)
{
    struct P p;
    switch (menu->state.phase) {
    case 0:
        p.b = menu->params.f4;
        p.a = 1;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuStatusPage_Enter(menu->statusPage);
        MainMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        StatusMenu_Open();
        MainMenu_PlayLeave(menu);
        MainMenu_SetPhase(((char *)&menu->state), 2);
        break;
    case 2:
        if (StatusMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            StatusMenu_Start();
            MainMenu_SetPhase(((char *)&menu->state), 3);
        }
        break;
    case 3:
        if (StatusMenu_IsDone())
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
        MainMenuStatusPage_Leave(menu->statusPage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}
}
