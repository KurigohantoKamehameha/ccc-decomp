#include "game/gfx_cmds.h"
extern "C" void sceGuScissor(int, int, int, int);

extern "C" int GfxCmd_RunScissor(GfxRectCmd *r)
{
    sceGuScissor(r->x0, r->y0, r->x1 - r->x0, r->y1 - r->y0);
    return 1;
}
