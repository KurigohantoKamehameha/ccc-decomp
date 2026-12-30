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

void MainMenuSavePage_Enter(void *pageArg)
{
    S1 *page = (S1 *)pageArg;
    page->f0 = 0;
    page->f4 = 0;
}

void MainMenuSavePage_Leave(void *unused)
{
}
