#include "game/tutorial.h"

extern "C" { void Tutorial_LoadPack(Tutorial *, int);
void Tutorial_SetPage(Tutorial *s, int page)
{
    int p = page;
    s->f48 = page;
    if (page < 0 || (int)p > 72) {
        s->f4C = 7;
    } else {
        s->f4C = 0;
        Tutorial_LoadPack(s, p);
    }
} }
