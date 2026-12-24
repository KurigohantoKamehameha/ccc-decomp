#include "game/gfx_cmds.h"

extern "C" char D_80019F[];
extern "C" int Gfx_UseTexture(int);
extern "C" int Gfx_BindTexture(int, int, int);
extern "C" int sceGuDisable(int);
extern "C" int sceGuTexFunc(int, int);
extern "C" int sceGuDrawArray(int, void *, int, int, int);
extern "C" int sceGuEnable(int);

extern "C" int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd)
{
    int r0 = Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture(r0, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (!(r0 != 0)) {
        sceGuDisable(0x9);
    }
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0);
    }
    sceGuDrawArray(0x4, (&D_80019F), 0x3, 0, (*(int *)&gfxPolyCmd->vertices));
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0x1);
    }
    if (!(r0 != 0)) {
        sceGuEnable(0x9);
    }
    return 0x1;
}
