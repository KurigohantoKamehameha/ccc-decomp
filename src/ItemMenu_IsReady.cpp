#include "game/screen_state.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"

extern "C" const ScreenStateFunc ItemMenu_UpdateOpen_method;

int ItemMenu_IsReady(void)
{
    if ((*(int *)&g_ItemMenu) == 0) {
        return 0;
    }
    int result = ItemMenu_IsState((ScreenState *)((*(int *)&g_ItemMenu) + 2700), ItemMenu_UpdateOpen_method);
    return result;
}
