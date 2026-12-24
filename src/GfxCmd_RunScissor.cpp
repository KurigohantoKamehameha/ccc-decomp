#include "game/gfx_cmds.h"
extern "C" void sceGuScissor(int, int, int, int);

extern "C" int GfxCmd_RunScissor(GfxRectCmd *gfxRectCmd)
{
    sceGuScissor(gfxRectCmd->x0, gfxRectCmd->y0, gfxRectCmd->x1 - gfxRectCmd->x0, gfxRectCmd->y1 - gfxRectCmd->y0);
    return 1;
}
