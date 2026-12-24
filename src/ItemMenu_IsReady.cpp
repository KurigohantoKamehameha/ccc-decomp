#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

extern "C" int g_ItemMenu;
extern "C" const ScreenStateFunc ItemMenu_UpdateOpen_method;

int ItemMenu_IsReady(void)
{
    if (g_ItemMenu == 0) {
        return 0;
    }
    int result = ItemMenu_IsState((ScreenState *)(g_ItemMenu + 2700), ItemMenu_UpdateOpen_method);
    return result;
}
