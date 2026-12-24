#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/psp_funcs.h"

int GfxCmd_RunScissor(GfxRectCmd *gfxRectCmd)
{
    sceGuScissor(gfxRectCmd->x0, gfxRectCmd->y0, gfxRectCmd->x1 - gfxRectCmd->x0, gfxRectCmd->y1 - gfxRectCmd->y0);
    return 1;
}
