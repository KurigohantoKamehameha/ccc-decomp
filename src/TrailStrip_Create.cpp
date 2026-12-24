#include "game/funcs.h"
inline void *operator new(unsigned n) { return Mem_New(n); }
struct V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct T { V points[32]; int index, texture, color; float width; int count; T() {} };
extern "C" void TrailStrip_AddPoint(T *, V *);
extern "C" T *TrailStrip_Create(float a, T *t, V *src, int c, int d){ int i; if (!t) t = new T; for (i = 0; i < 32; i++) t->points[i] = *src; t->texture = c; t->color = d; t->width = a; t->index = 0; t->count = 0; TrailStrip_AddPoint(t, src); return t; }
