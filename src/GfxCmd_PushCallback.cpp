#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"

int GfxCmd_PushCallback(int v, int layer, int pri)
{
    GfxCmd *c = (GfxCmd *)GfxCmd_New(0xC);
    if (!c)
        return 0;
    GfxCmd_Push(c, layer, pri);
    c->type = 0xD;
    c->value = v;
    return 1;
}
