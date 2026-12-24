#include "game/funcs.h"

struct Sync {
    int flag;
    void *buf;
};

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

extern "C" void MovieFlags_Release(void *p);
extern "C" int sceKernelDeleteEventFlag(int id);

extern "C" int MovieSync_Release(Sync *s)
{
    int r = 0;
    void *buf = s->buf;
    if (buf != 0) {
        R<Sync> h(s);
        MovieFlags_Release(buf);
        Heap_FreeOrFail(Heap_Get(3), h.p->buf);
        s = h.p;
        s->buf = 0;
    }
    sceKernelDeleteEventFlag(s->flag);
    return r;
}
