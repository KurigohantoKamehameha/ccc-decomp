#include "game/vec.h"
#include "game/mem_funcs.h"
#include "game/trail_strip_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct TrailStripView {
    Vec3WA points[32];
    int index, texture, color;
    float width;
    int count;

    TrailStripView() {}
};

extern "C" TrailStripView *TrailStrip_Create(float a, TrailStripView *t, Vec3WA *src, int c, int d)
{
    int i;
    if (!t)
        t = new TrailStripView;
    for (i = 0; i < 32; i++)
        t->points[i] = *src;
    t->texture = c;
    t->color = d;
    t->width = a;
    t->index = 0;
    t->count = 0;
    TrailStrip_AddPoint((TrailStrip *)t, (const Vec3W *)src);
    return t;
}
