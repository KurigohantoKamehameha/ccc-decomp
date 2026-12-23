#include "game/funcs.h"
#include "game/protos.h"
#include "game/gfx_cmd.h"
struct CmdR { int type; CmdR *next; int x0; int y0; int x1; int y1; };
static inline void ClampI(int *v, int lo, int hi) { *v = *v < lo ? lo : (*v > hi ? hi : *v); }
extern "C" int GfxCmd_PushScissor(GfxCmd *r, int layer, int pri, float dx, float dy)
{
    CmdR *cmd = (CmdR *)GfxCmd_New(0x18);
    if (cmd) {
        GfxCmd_Push(cmd, layer, pri);
        cmd->type = 3;
        {
            int x0 = r->type + (int)dx, y0 = ((int)r->next) + (int)dy, x1 = r->f8 + (int)dx, y1 = r->fC + (int)dy;
            cmd->x0 = x0;
            cmd->y0 = y0;
            cmd->x1 = x1;
            cmd->y1 = y1;
        }
        ClampI(&cmd->x0, 0, 0x1E0);
        ClampI(&cmd->x1, 0, 0x1E0);
        ClampI(&cmd->y0, 0, 0x110);
        ClampI(&cmd->y1, 0, 0x110);
        return 1;
    }
    return 0;
}
