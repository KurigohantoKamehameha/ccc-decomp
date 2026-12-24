#include "game/prim_filter_funcs.h"

extern "C" void *g_PrimFilterBuffer;

void *PrimFilter_GetBuffer(void)
{
    return g_PrimFilterBuffer;
}
