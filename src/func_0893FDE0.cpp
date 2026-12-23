#include "game/vec.h"

template<class T> struct R { T *p; R() {} R(T *q) : p(q) {} };
struct I { int v; I(int x) : v(x) {} };
struct T { void *f0; int f4; int p8[2]; Vec3 f10; };
extern "C" void *func_089479AC(unsigned int);
extern "C" void sceVfpuMemset(void *, int, unsigned int);
extern "C" void sceVfpuMemcpy(void *, const void *, unsigned int);
extern "C" T *func_0893FDE0(int n, const Vec3 *v)
{
    R<T> rt;
    R<const Vec3> rv(v);
    I rn(n);
    T *t;
    t = (T *)func_089479AC(sizeof(T));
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
        b = func_089479AC(sz);
        rt.p->f0 = b;
        sceVfpuMemset(b, 0, sz);
        sceVfpuMemcpy(&rt.p->f10, rv.p, sizeof(Vec3));
        t = rt.p;
        t->f4 = rn.v;
    }
    return t;
}
