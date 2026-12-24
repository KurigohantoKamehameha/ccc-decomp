#include "game/prim_filter_funcs.h"
#include "game/prim_filter_globals.h"

void PrimFilter_ClearFlags(unsigned int m)
{
    g_PrimFilterFlags &= ~m;
}
