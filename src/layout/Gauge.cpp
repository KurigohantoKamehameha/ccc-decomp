#include "game/addr.h"
#include "game/gfx_funcs.h"
#include "game/vec_copy.h"
#include "game/gauge.h"
#include "game/gauge_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"

extern "C" {
extern const TexColorVertex g_GaugeQuad[4];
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

void Gauge_Dtor(Addr gauge, int mode)
{
    if (gauge == 0) {
        return;
    }
    Gauge_Release((void *)gauge);
    if ((mode & 1) == 0) {
        return;
    }
    Mem_Free((void *)(gauge));
}

void Gauge_Setup(Gauge *gauge, const Vec2W *size, Vec2A *pos, Addr image, int layer, int priority, float rate)
{
    Gauge_SetImage(gauge, image);
    Gauge_SetRate(gauge, rate);
    Gauge_SetPos(gauge, (const Pos2W *)pos);
    (*(Vec2W *)&gauge->width) = *size;
    gauge->layer = layer;
    gauge->priority = priority;
}

void Gauge_Release(void *unused)
{
}

void Gauge_SetImage(Gauge *gauge, Addr image)
{
    gauge->image = image;
}

void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W)
{
    Pos2W *delta = (Pos2W *)gauge;
    const Pos2W *s = pos2W;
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
    Gfx_DrawPoly(q, gauge->x, gauge->y, 0, 0, gauge->image, gauge->layer, gauge->priority);
}
