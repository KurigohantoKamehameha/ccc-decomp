#include "game/funcs.h"
#include "game/vec.h"

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

struct T {
    Vec3WA points[32];
    int index, texture, color;
    float width;
    int count;

    T() {}
};

extern "C" void TrailStrip_AddPoint(T *, Vec3WA *);

extern "C" T *TrailStrip_Create(float a, T *t, Vec3WA *src, int c, int d)
{
    int i;
    if (!t)
        t = new T;
    for (i = 0; i < 32; i++)
        t->points[i] = *src;
    t->texture = c;
    t->color = d;
    t->width = a;
    t->index = 0;
    t->count = 0;
    TrailStrip_AddPoint(t, src);
    return t;
}
