#include "game/svt_select_funcs.h"
#include "game/svt_select_globals.h"

int SvtSelect_IsDone(void)
{
    return (*(unsigned int *)&g_SvtSelect) < 1;
}
