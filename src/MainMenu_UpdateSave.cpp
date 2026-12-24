#include "game/screen_state.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/layout_funcs.h"
#include "game/main_menu_save_page_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
struct G {
    char p[0x48];
    int saveDialog;
};

extern const ScreenStateFunc MainMenu_UpdateMain_method;
extern struct G *g_SystemDialog;

void MainMenu_UpdateSave(MainMenu *menu)
{
    MainMenuParams p;
    if (!g_SystemDialog)
        MainMenu_SetPhase(&menu->state, 6);
    else if (!g_SystemDialog->saveDialog)
        MainMenu_SetPhase(&menu->state, 6);
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 5;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSavePage_Enter(menu->savePage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        SaveMenu_Open(0, -1, -1);
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (SaveMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            SaveMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3: {
        int r = SaveMenu_IsDone();
        if (r == 1)
            MainMenu_SetPhase(&menu->state, 4);
        else if (menu->saveFinished == 1)
            MainMenu_SetPhase(&menu->state, 6);
    } break;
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
        MainMenuSavePage_Leave(menu->savePage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}
}
