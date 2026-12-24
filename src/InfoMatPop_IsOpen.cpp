#include "game/info_mat_pop_funcs.h"

extern "C" int g_InfoMatPop;

int InfoMatPop_IsOpen(void)
{
    return g_InfoMatPop != 0;
}
