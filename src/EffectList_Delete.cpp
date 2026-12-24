#include "game/effect.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct O {
    Effect *arr;
    int n;
    int used;
};

extern "C" void Effect_Release(Effect *);

extern "C" void EffectList_Delete(O *o, Effect *e)
{
    int i;
    if (o == 0 || o->arr == 0 || e == 0)
        return;
    for (i = 0; i < o->n; i++) {
        if (&o->arr[i] == e) {
            R<O> r(o);
            Effect_Release(&o->arr[i]);
            int z = 0;
            int k = r.p->used - 1;
            O *q = r.p;
            q->used = k;
            if (k >= 0)
                z = k;
            q->used = z;
            return;
        }
    }
}
