#include "game/screen_state.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/sg_funcs.h"
#include "game/layout_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
struct G {
    char p[0x48];
    int f48;
};

extern const ScreenStateFunc MainMenu_UpdateMain_method;
extern struct G *g_SystemDialog;

void MainMenu_UpdateSg(MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 2;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSgPage_Enter(&menu->sgPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (Sg_Open(0, 9) == 1) {
            MainMenu_PlayLeave((Layout *)menu);
            MainMenu_SetPhase(&menu->state, 2);
        } else
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 2:
        if (Sg_IsReady() && MainMenu_IsLeaveDone(menu)) {
            Sg_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (Sg_IsDone() == 1)
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuSgPage_Leave(&menu->sgPage);
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}
}
