#include "game/save_menu.h"
#include "game/save_menu_funcs.h"

extern "C" {
int SaveMenu_HasTwoEntries(SaveMenu *menu)
{
    int temp_a0;
    temp_a0 = menu->mode;
    if ((((temp_a0 == 1) || (temp_a0 == 2)) || (temp_a0 == 3)) || (temp_a0 == 5)) {
        temp_a0 = 1;
        return temp_a0;
    }
    return 0;
}
}
