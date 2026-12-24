#include "game/heap_funcs.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"

struct Sync {
    int flag;
    void *buf;
};

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

extern "C" int sceKernelDeleteEventFlag(int id);

int MovieSync_Release(Sync *s)
{
    int r = 0;
    void *buf = s->buf;
    if (buf != 0) {
        R<Sync> h(s);
        MovieFlags_Release((MovieFlags *)buf);
        Heap_FreeOrFail(Heap_Get(3), h.p->buf);
        s = h.p;
        s->buf = 0;
    }
    sceKernelDeleteEventFlag(s->flag);
    return r;
}
