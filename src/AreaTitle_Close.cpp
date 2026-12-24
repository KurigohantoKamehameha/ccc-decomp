#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/area_title_globals.h"

void AreaTitle_Close(void)
{
    if (!(g_AreaTitle == 0)) {
        g_AreaTitle->done = 0x1;
    }
    g_AreaTitle = 0;
    return;
}
