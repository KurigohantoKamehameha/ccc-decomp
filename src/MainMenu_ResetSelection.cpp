#include "game/main_menu_funcs.h"

struct S1 {
    char pad0[0x36C];
    int selection;
    char pad370[0x8];
    int f378;
};

void MainMenu_ResetSelection(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->selection = 0;
    p0->f378 = -1;
}
