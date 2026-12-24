#include "game/title_screen.h"
#include "game/mob_funcs.h"
#include "game/title_funcs.h"
#include "game/layout_funcs.h"

void Title_PlayCursorMotion(Title *title, int a, int b)
{
    int c = -1;
    if (a == 0 && b == 1)
        c = 2;
    else if (a == 1 && b == 2)
        c = 8;
    else if (a == 2 && b == 0)
        c = 9;
    else if (a == 0 && b == 2)
        c = 0xB;
    else if (a == 2 && b == 1)
        c = 0xA;
    else if (a == 1 && b == 0)
        c = 4;
    if (c >= 0)
        Mob_Play((Mob *)(*(int *)&title->mob), -1, c, 0);
}
