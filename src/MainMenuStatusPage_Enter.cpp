#include "game/main_menu_status_page_funcs.h"

struct S {
    int v;
};

void MainMenuStatusPage_Enter(void *sArg)
{
    S *s = (S *)sArg;
    s->v = 0;
}
