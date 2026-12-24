#include "game/info_mat_pop.h"
#include "game/info_mat_pop_funcs.h"

extern "C" InfoMatPop *g_InfoMatPop;

void InfoMatPop_Close(void)
{
    if (g_InfoMatPop) {
        g_InfoMatPop->done = 1;
        g_InfoMatPop = 0;
    }
}
