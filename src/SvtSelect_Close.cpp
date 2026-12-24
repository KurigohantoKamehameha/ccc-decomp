#include "game/svt_select.h"

extern "C" SvtSelect *g_SvtSelect;

extern "C" void SvtSelect_Close(void)
{
    if (g_SvtSelect) {
        g_SvtSelect->done = 1;
        g_SvtSelect = 0;
    }
}
