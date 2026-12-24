#include "game/info_mat_pop.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_mat_pop_globals.h"

void InfoMatPop_Close(void)
{
    if (g_InfoMatPop) {
        g_InfoMatPop->done = 1;
        g_InfoMatPop = 0;
    }
}
