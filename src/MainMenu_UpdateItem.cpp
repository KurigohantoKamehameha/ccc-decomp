#include "game/screen_state.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/item_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
struct G {
    char p[0x48];
    int f48;
};

extern const ScreenStateFunc MainMenu_UpdateMain_method;
extern struct G *g_SystemDialog;

void MainMenu_UpdateItem(MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 4;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuItemPage_Enter(menu->itemPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        ItemMenu_Open();
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (ItemMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            ItemMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (ItemMenu_IsDone() == 1)
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu) == 1)
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuItemPage_Leave(menu->itemPage);
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}
}
