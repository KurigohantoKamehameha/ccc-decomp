#include "game/status_menu_funcs.h"

extern "C" unsigned int g_StatusMenu;

int StatusMenu_IsDone(void)
{
    return g_StatusMenu < 1;
}
