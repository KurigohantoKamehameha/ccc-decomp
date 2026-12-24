#include "game/main_menu.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"

int MainMenu_IsReturnDone(MainMenu *menu)
{
    return Layout_IsMotionStop(&menu->mainLayout);
}
