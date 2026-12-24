#include "game/edram_funcs.h"
#include "game/prim_filter_funcs.h"

extern "C" void *g_PrimFilterBuffer;
extern "C" const char D_089BE420[];

void PrimFilter_InitBuffer(void)
{
    g_PrimFilterBuffer = Edram_New(0x10000, D_089BE420, 0x29);
}
