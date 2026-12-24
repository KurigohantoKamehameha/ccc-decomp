#include "game/gfx_cmds.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/gfx_cmd.h"

static inline void ClampI(int *v, int lo, int hi)
{
    *v = *v < lo ? lo : (*v > hi ? hi : *v);
}

struct GfxBounds {
    int x0, y0, x1, y1;
};

extern "C" int GfxCmd_PushScissor(GfxBounds *r, int layer, int pri, float dx, float dy)
{
    GfxRectCmd *cmd = (GfxRectCmd *)GfxCmd_New(0x18);
    if (cmd) {
        GfxCmd_Push(cmd, layer, pri);
        cmd->type = 3;
        {
            int x0 = r->x0 + (int)dx, y0 = r->y0 + (int)dy, x1 = r->x1 + (int)dx, y1 = r->y1 + (int)dy;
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
