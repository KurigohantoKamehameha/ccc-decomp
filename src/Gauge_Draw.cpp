#include "game/gauge.h"

struct Vtx { float u, v; int color; float x, y, z; };

extern "C" const Vtx g_GaugeQuad[4];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void Gfx_DrawPoly(Vtx *, float, float, float, int, int, int, int, int);
extern "C" void Gauge_Draw(Gauge *g)
{
    Vtx q[4];
    memcpy(q, g_GaugeQuad, sizeof(q));
    q[0].color = g->color;
    q[0].y = g->height;
    q[1].color = g->color;
    q[1].x = (g->width * g->rate);
    q[1].y = g->height;
    q[2].color = g->color;
    q[3].color = g->color;
    q[3].x = (g->width * g->rate);
    Gfx_DrawPoly(q, g->x, g->y, g->y, 0, 0, g->image, g->layer, g->priority);
}
