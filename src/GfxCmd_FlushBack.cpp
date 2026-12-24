#include "game/gfx_cmd_funcs.h"
#include "game/psp_funcs.h"

extern "C" int g_GfxLayerCount;

void GfxCmd_FlushBack(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    int s = (int)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 1);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)s);
}
