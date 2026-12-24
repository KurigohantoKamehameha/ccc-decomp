#include "game/main_menu.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"

void MainMenu_IsReturnDone(MainMenu *menu)
{
    Layout_IsMotionStop(&menu->mainLayout);
}
