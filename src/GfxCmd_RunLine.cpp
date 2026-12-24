#include "game/gfx_vertex.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
struct O {
    char p[8];
    float x0, y0, x1, y1;
    int blend;
    unsigned int color0;
    unsigned int color1;
};

int GfxCmd_RunLine(void *oArg)
{
    O *o = (O *)oArg;
    struct ColorVertex *v = (ColorVertex *)sceGuGetMemory(0x20);
    int r;
    sceGuDisable(9);
    Gfx_BindTexture(0, o->blend, -1);
    v[0].x = o->x0;
    v[0].y = o->y0;
    v[0].color = o->color0;
    v[1].x = o->x1;
    v[1].y = o->y1;
    v[1].color = o->color1;
    r = 1;
    sceGuDrawArray(1, (void *)0x80019C, 2, 0, v);
    sceGuEnable(9);
    return r;
}
}
