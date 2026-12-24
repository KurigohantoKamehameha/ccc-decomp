#include "game/svt_select_funcs.h"
#include "game/svt_select_globals.h"

extern "C" {

void SvtSelect_StaticInit(void)
{
    *((int *)(((signed char *)(&g_SvtSelectText)) + 4)) = (*((int *)(((signed char *)(&g_SvtSelectText)) + 0)) = 0);
}
}
