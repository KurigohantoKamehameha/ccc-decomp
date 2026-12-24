#include "game/gfx_vertex.h"

extern "C" {
struct O {
    char p[8];
    int x0, y0, x1, y1, blend;
    unsigned int lineColor;
};
struct ColorVertex *sceGuGetMemory(int);
void sceGuDisable(int);
void Gfx_BindTexture(int, int, int);
void sceGuDrawArray(int, int, int, void *, void *);
void sceGuEnable(int);

int GfxCmd_RunRectOutline(void *oArg)
{
    O *o = (O *)oArg;
    struct ColorVertex *v = sceGuGetMemory(0x50);
    unsigned int c;
    sceGuDisable(9);
    Gfx_BindTexture(0, o->blend, -1);
    v[0].x = o->x0;
    v[0].y = o->y0;
    v[1].x = o->x1;
    v[1].y = o->y0;
    v[2].x = o->x1;
    v[2].y = o->y1;
    v[3].x = o->x0;
    v[3].y = o->y1;
    v[4].x = o->x0;
    v[4].y = o->y0;
    c = o->lineColor;
    v[0].color = c;
    v[1].color = c;
    v[2].color = c;
    v[3].color = c;
    v[4].color = c;
    sceGuDrawArray(2, 0x80019C, 5, 0, v);
    sceGuEnable(9);
    return 1;
}
}
