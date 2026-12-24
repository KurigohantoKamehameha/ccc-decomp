#include "game/area_title.h"

extern "C" AreaTitle *g_AreaTitle;

extern "C" void AreaTitle_Close(void)
{
    if (!(g_AreaTitle == 0)) {
        g_AreaTitle->done = 0x1;
    }
    g_AreaTitle = 0;
    return;
}
