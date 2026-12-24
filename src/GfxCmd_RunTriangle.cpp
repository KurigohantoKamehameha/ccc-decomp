#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" char D_80019F[];

int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd)
{
    int r0 = (int)Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture((TexRef *)r0, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (!(r0 != 0)) {
        sceGuDisable(0x9);
    }
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0);
    }
    sceGuDrawArray(0x4, (&D_80019F), 0x3, 0, (const void *)(*(int *)&gfxPolyCmd->vertices));
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0x1);
    }
    if (!(r0 != 0)) {
        sceGuEnable(0x9);
    }
    return 0x1;
}
