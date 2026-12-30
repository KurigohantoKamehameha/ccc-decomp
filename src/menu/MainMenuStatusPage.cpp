#include "game/mob.h"
#include "game/main_menu_status_page_funcs.h"

void *MainMenuStatusPage_Ctor(void *p)
{
    return p;
}

void MainMenuStatusPage_Enter(void *sArg)
{
    LayoutColor *s = (LayoutColor *)sArg;
    s->word = 0;
}

void MainMenuStatusPage_Leave(void *unused)
{
}
