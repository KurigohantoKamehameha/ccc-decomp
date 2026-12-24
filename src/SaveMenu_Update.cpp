#include "game/save_menu.h"
#include "game/save_menu_funcs.h"

extern "C" {
void SaveMenu_Update(SaveMenu *menu)
{
    int m = menu->view;
    if (m == 1)
        SaveMenu_UpdateMain(menu);
    else if (m == 0)
        SaveMenu_UpdateTwoEntryMain(menu);
    else if (m == 2)
        SaveMenu_UpdateAutoSave(menu);
}
}
