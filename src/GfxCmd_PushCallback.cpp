#include "game/gfx_cmd.h"

extern "C" GfxCmd *GfxCmd_New(int);
extern "C" int GfxCmd_Push(GfxCmd *, int, int);

extern "C" int GfxCmd_PushCallback(int v, int layer, int pri)
{
    GfxCmd *c = GfxCmd_New(0xC);
    if (!c)
        return 0;
    GfxCmd_Push(c, layer, pri);
    c->type = 0xD;
    c->value = v;
    return 1;
}
