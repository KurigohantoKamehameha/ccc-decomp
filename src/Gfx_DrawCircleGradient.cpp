#include "game/gfx_cmds.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" int Gfx_DrawCircleGradient(
    int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, pri);
    cmd->type = 5;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->segments = a;
    cmd->texture = e;
    cmd->blend = d;
    cmd->centerColor = b;
    cmd->edgeColor = c;
    return 1;
}
