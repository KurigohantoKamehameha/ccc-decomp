#include "game/screen_state.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
struct P {
    int a;
    float b;
};

extern const ScreenStateFunc MainMenu_UpdateMain_method;

void MainMenu_UpdateStatus(MainMenu *menu)
{
    struct P p;
    switch (menu->state.phase) {
    case 0:
        p.b = menu->params.f4;
        p.a = 1;
        MainMenu_SetParam(((char *)&menu->state), (const MainMenuParams *)&p);
        MainMenuStatusPage_Enter(menu->statusPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        StatusMenu_Open();
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (StatusMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            StatusMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (StatusMenu_IsDone())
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
        MainMenuStatusPage_Leave(menu->statusPage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}
}
