#include "game/status_menu_funcs.h"

extern "C" int g_StatusMenu;

void StatusMenu_Start(void)
{
    unsigned char l0;
    if (g_StatusMenu != 0) {
        l0 = 1;
        StatusMenu_SetParam(((char *)g_StatusMenu + 3980), (&l0));
    }
}
