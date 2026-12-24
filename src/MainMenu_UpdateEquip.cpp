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
void MainMenuEquipPage_Enter(void *);
void MainMenuEquipPage_Leave(void *);
int EquipMenu_Open(int, int);
int EquipMenu_IsReady(void);
void EquipMenu_Start(void);
int EquipMenu_IsDone(void);

void MainMenu_UpdateEquip(struct MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 3;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuEquipPage_Enter(&menu->equipPage);
        MainMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (EquipMenu_Open(-1, -1) == 1) {
            MainMenu_PlayLeave(menu);
            MainMenu_SetPhase(((char *)&menu->state), 2);
        } else
            MainMenu_SetPhase(((char *)&menu->state), 6);
        break;
    case 2:
        if (EquipMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            EquipMenu_Start();
            MainMenu_SetPhase(((char *)&menu->state), 3);
        }
        break;
    case 3:
        if (EquipMenu_IsDone() == 1)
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
        MainMenuEquipPage_Leave(&menu->equipPage);
        break;
    }
    MainMenu_UpdateLayout(((char *)&menu->mainLayout));
}
}
