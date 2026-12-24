#include "game/tutorial.h"

extern "C" { void Tutorial_LoadPack(Tutorial *, int);
void Tutorial_SetPage(Tutorial *tutorial, int page)
{
    int p = page;
    tutorial->f48 = page;
    if (page < 0 || (int)p > 72) {
        tutorial->f4C = 7;
    } else {
        tutorial->f4C = 0;
        Tutorial_LoadPack(tutorial, p);
    }
} }
