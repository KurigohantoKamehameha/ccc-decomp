#include "game/vec_copy.h"
#include "game/gauge.h"
#include "game/gauge_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"

extern "C" {
extern const TexColorVertex g_GaugeQuad[4];
extern void Gfx_DrawPoly(TexColorVertex *, float, float, float, int, int, int, int, int);
}

Gauge *Gauge_Ctor(Gauge *gauge)
{
    gauge->x = 0.0f;
    gauge->y = 0.0f;
    gauge->width = 1.0f;
    gauge->height = 1.0f;
    gauge->rate = 1.0f;
    gauge->image = -1;
    gauge->layer = 0;
    gauge->priority = 0;
    gauge->color = -1;
    return gauge;
}

void Gauge_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Gauge_Release((void *)p0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}

void Gauge_Setup(Gauge *gauge, const Vec2W *vector, Vec2A *src, int a, int layer, int priority, float f)
{
    Gauge_SetImage(gauge, a);
    Gauge_SetRate(gauge, f);
    Gauge_SetPos(gauge, (const Pos2W *)src);
    (*(Vec2W *)&gauge->width) = *vector;
    gauge->layer = layer;
    gauge->priority = priority;
}

void Gauge_Release(void *arg0)
{
}

void Gauge_SetImage(Gauge *gauge, int image)
{
    gauge->image = image;
}

void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W)
{
    Pos2W *delta = (Pos2W *)gauge;
    const Pos2W *s = (const Pos2W *)pos2W;
    *delta = *s;
}

void Gauge_SetColor(Gauge *gauge, int color)
{
    gauge->color = color;
}

template <class Pos2W> inline Pos2W Clamp(const Pos2W &v, const Pos2W &lo, const Pos2W &hi)
{
    return v >= lo ? (hi < v ? hi : v) : lo;
}

void Gauge_SetRate(Gauge *gauge, float v)
{
    gauge->rate = Clamp<float>(v, 0.0f, 1.0f);
}

void Gauge_Draw(Gauge *gauge)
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
