#include "game/main_menu_status_page_funcs.h"

void *MainMenuStatusPage_Ctor(void *p)
{
    return p;
}

struct S {
    int v;
};

void MainMenuStatusPage_Enter(void *sArg)
{
    S *s = (S *)sArg;
    s->v = 0;
}

void MainMenuStatusPage_Leave(void *arg0)
{
}
