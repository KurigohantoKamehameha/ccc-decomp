#include "game/area_title.h"
#include "game/area_title_funcs.h"

extern "C" AreaTitle *g_AreaTitle;

void AreaTitle_Close(void)
{
    if (!(g_AreaTitle == 0)) {
        g_AreaTitle->done = 0x1;
    }
    g_AreaTitle = 0;
    return;
}
