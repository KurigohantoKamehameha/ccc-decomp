#include "game/vec.h"
#include "game/trail.h"

template <class Trail> struct R {
    Trail *p;

    R() {}

    R(Trail *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

extern "C" void *EffectHeap_New(unsigned int);
extern "C" void sceVfpuMemset(void *, int, unsigned int);
extern "C" void sceVfpuMemcpy(void *, const void *, unsigned int);

extern "C" Trail *Trail_New(int n, const Vec3 *v)
{
    R<Trail> rt;
    R<const Vec3> rv(v);
    I rn(n);
    Trail *t;
    t = (Trail *)EffectHeap_New(sizeof(Trail));
    rt.p = t;
    sceVfpuMemset(t, 0, sizeof(Trail));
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
