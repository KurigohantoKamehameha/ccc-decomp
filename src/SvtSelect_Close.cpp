#include "game/svt_select.h"
#include "game/svt_select_funcs.h"

extern "C" SvtSelect *g_SvtSelect;

void SvtSelect_Close(void)
{
    if (g_SvtSelect) {
        g_SvtSelect->done = 1;
        g_SvtSelect = 0;
    }
}
