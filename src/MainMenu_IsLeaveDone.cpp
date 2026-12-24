#include "game/layout.h"
#include "game/main_menu.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"

int MainMenu_IsLeaveDone(MainMenu *menu)
{
    int result = Layout_IsMotionStopAt((Layout *)((char *)&menu->mainLayout), 1);
    return result;
}
