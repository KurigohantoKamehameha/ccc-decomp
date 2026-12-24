#include "game/gfx_cmd_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/psp_funcs.h"

extern "C" int g_GfxLayerCount;

void GfxCmd_FlushFront(void)
{
    int i;
    int s;
    PrimFilter_Capture();
    s = (int)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 0);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)s);
}
