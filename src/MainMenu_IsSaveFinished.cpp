#include "game/main_menu_funcs.h"

struct S1 {
    char pad0[0x4D0];
    unsigned char saveFinished;
};

extern "C" S1 g_MainMenu;

unsigned char MainMenu_IsSaveFinished(void)
{
    return g_MainMenu.saveFinished;
}
