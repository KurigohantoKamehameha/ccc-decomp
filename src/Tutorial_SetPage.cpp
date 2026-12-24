#include "game/tutorial.h"

extern "C" {
void Tutorial_LoadPack(Tutorial *, int);

void Tutorial_SetPage(Tutorial *tutorial, int page)
{
    int p = page;
    tutorial->tutorialId = page;
    if (page < 0 || (int)p > 72) {
        tutorial->state = 7;
    } else {
        tutorial->state = 0;
        Tutorial_LoadPack(tutorial, p);
    }
}
}
