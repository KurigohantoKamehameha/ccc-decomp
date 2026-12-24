#include "game/gauge.h"
#include "game/gfx_vertex.h"

extern "C" const TexColorVertex g_GaugeQuad[4];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void Gfx_DrawPoly(TexColorVertex *, float, float, float, int, int, int, int, int);

extern "C" void Gauge_Draw(Gauge *gauge)
{
    TexColorVertex q[4];
    memcpy(q, g_GaugeQuad, sizeof(q));
    q[0].color = gauge->color;
    q[0].y = gauge->height;
    q[1].color = gauge->color;
    q[1].x = (gauge->width * gauge->rate);
    q[1].y = gauge->height;
    q[2].color = gauge->color;
    q[3].color = gauge->color;
    q[3].x = (gauge->width * gauge->rate);
    Gfx_DrawPoly(q, gauge->x, gauge->y, gauge->y, 0, 0, gauge->image, gauge->layer, gauge->priority);
}
