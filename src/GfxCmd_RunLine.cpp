#include "game/gfx_vertex.h"

extern "C" {
struct O {
    char p[8];
    float x0, y0, x1, y1;
    int blend;
    unsigned int color0;
    unsigned int color1;
};
struct ColorVertex *sceGuGetMemory(int);
void sceGuDisable(int);
void Gfx_BindTexture(int, int, int);
void sceGuDrawArray(int, int, int, void *, void *);
void sceGuEnable(int);

int GfxCmd_RunLine(void *oArg)
{
    O *o = (O *)oArg;
    struct ColorVertex *v = sceGuGetMemory(0x20);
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
    sceGuDrawArray(1, 0x80019C, 2, 0, v);
    sceGuEnable(9);
    return r;
}
}
