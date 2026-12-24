#include "game/save_menu_funcs.h"

extern "C" unsigned int g_SaveMenu;

int SaveMenu_IsDone(void)
{
    return g_SaveMenu < 1;
}
