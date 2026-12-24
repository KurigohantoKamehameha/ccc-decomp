#include "game/vec.h"
#include "game/trail.h"
#include "game/effect_heap_funcs.h"
#include "game/trail_funcs.h"
#include "game/vfpu_funcs.h"

template <class Trail> struct R {
    Trail *p;

    R() {}

    R(Trail *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

Trail *Trail_New(int n, const Vec3 *v)
{
    R<Trail> rt;
    R<const Vec3> rv(v);
    I rn(n);
    Trail *t;
    t = (Trail *)EffectHeap_New(sizeof(Trail));
    rt.p = t;
    sceVfpuMemset((unsigned char *)t, 0, sizeof(Trail));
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
        sceVfpuMemset((unsigned char *)b, 0, sz);
        sceVfpuMemcpy((unsigned int *)&rt.p->axis, (const unsigned int *)rv.p, sizeof(Vec3));
        t = rt.p;
        t->count = rn.v;
    }
    return t;
}
