#include "game/prim_filter_funcs.h"
#include "game/prim_filter_globals.h"

void PrimFilter_SetFlags(unsigned int m)
{
    g_PrimFilterFlags = m | g_PrimFilterFlags;
}
