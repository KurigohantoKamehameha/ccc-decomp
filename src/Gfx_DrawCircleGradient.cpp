#include "game/gfx_cmds.h"
#include "game/funcs.h"
#include "game/protos.h"
extern "C" int Gfx_DrawCircleGradient(int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, pri);
    cmd->type = 5;
    cmd->f8 = x0;
    cmd->fC = y0;
    cmd->f10 = x1;
    cmd->f14 = y1;
    cmd->f18 = x2;
    cmd->f1C = a;
    cmd->f20 = e;
    cmd->f24 = d;
    cmd->f28 = b;
    cmd->f2C = c;
    return 1;
}
