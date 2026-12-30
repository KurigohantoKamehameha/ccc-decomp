#include "game/main_menu_save_page_funcs.h"

void *MainMenuSavePage_Ctor(void *p)
{
    MainMenuSavePage_Enter(p);
    return p;
}

struct S1 {
    int f0;
    int f4;
};

void MainMenuSavePage_Enter(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = 0;
    p0->f4 = 0;
}

void MainMenuSavePage_Leave(void *unused)
{
}
