#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"

int Gfx_DrawRingGradient(int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2, float y2)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 6;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->radius2 = y2;
    cmd->segments = a;
    cmd->texture = e;
    cmd->blend = d;
    cmd->color = b;
    cmd->color2 = c;
    return 0;
}
