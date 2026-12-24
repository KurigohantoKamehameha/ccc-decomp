#include "game/vec.h"

template<class T> struct R { T *p; R() {} R(T *q) : p(q) {} };
struct I { int v; I(int x) : v(x) {} };
struct T { void *segments; int count; int p8[2]; Vec3 axis; };
extern "C" void *EffectHeap_New(unsigned int);
extern "C" void sceVfpuMemset(void *, int, unsigned int);
extern "C" void sceVfpuMemcpy(void *, const void *, unsigned int);
extern "C" T *Trail_New(int n, const Vec3 *v)
{
    R<T> rt;
    R<const Vec3> rv(v);
    I rn(n);
    T *t;
    t = (T *)EffectHeap_New(sizeof(T));
    rt.p = t;
    sceVfpuMemset(t, 0, sizeof(T));
    t = rt.p;
    v = rv.p;
    n = rn.v;
    if (t) {
        unsigned int sz;
        void *b;
        rn.v = n;
        rv.p = v;
        sz = n * 32;
        rt.p = t;
        b = EffectHeap_New(sz);
        rt.p->segments = b;
        sceVfpuMemset(b, 0, sz);
        sceVfpuMemcpy(&rt.p->axis, rv.p, sizeof(Vec3));
        t = rt.p;
        t->count = rn.v;
    }
    return t;
}
