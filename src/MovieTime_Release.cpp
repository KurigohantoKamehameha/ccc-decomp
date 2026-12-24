#include "game/funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct O {
    int a, b;
    void *buf;
};

extern "C" int MovieTime_Release(void *oArg)
{
    O *o = (O *)oArg;
    if (o->buf) {
        R<O> r(o);
        Heap_FreeOrFail(Heap_Get(3), r.p->buf);
        r.p->buf = 0;
    }
    return 0;
}
