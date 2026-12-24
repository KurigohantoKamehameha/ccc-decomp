#include "game/svt_select_funcs.h"

extern "C" unsigned int g_SvtSelect;

int SvtSelect_IsDone(void)
{
    return g_SvtSelect < 1;
}
