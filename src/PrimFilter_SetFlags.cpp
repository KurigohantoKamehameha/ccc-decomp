#include "game/prim_filter_funcs.h"

extern "C" unsigned int g_PrimFilterFlags;

void PrimFilter_SetFlags(unsigned int m)
{
    g_PrimFilterFlags = m | g_PrimFilterFlags;
}
