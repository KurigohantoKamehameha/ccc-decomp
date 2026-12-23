#include "game/gfx_cmds.h"
#include "game/funcs.h"
#include "game/protos.h"
extern "C" int Gfx_DrawRingGradient(int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2, float y2)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, pri);
    cmd->type = 6;
    cmd->f8 = x0;
    cmd->fC = y0;
    cmd->f10 = x1;
    cmd->f14 = y1;
    cmd->f18 = x2;
    cmd->f1C = y2;
    cmd->f20 = a;
    cmd->f24 = e;
    cmd->f28 = d;
    cmd->f2C = b;
    cmd->f30 = c;
    return 0;
}
