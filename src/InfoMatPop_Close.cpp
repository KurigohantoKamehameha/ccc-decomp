#include "game/info_mat_pop.h"

extern "C" InfoMatPop *g_InfoMatPop;

extern "C" void InfoMatPop_Close(void)
{
    if (g_InfoMatPop) {
        g_InfoMatPop->done = 1;
        g_InfoMatPop = 0;
    }
}
