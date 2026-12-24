#include "game/save_menu_funcs.h"

int SaveMenu_GetDecideMotion(SaveMenu *saveMenu)
{
    int r = 4;
    if (SaveMenu_HasTwoEntries(saveMenu))
        r = 4;
    return r;
}
