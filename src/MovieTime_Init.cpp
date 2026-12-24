#include "game/movie_time.h"
#include "game/funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

extern "C" float sceDisplayGetFramePerSec(void);
extern "C" char D_08A1D2C8[];
extern "C" int g_MovieFrameTicks;

extern "C" int MovieTime_Init(MovieTime *s, int a, int b, int n)
{
    I hn(n);
    R<MovieTime> hs(s);
    void *buf;
    s->video = a;
    s->audio = b;
    s->buffer = (int *)0;
    buf = Heap_NewOrFail(Heap_Get(3), hn.v * 4, 2, 0x10, D_08A1D2C8, 0x9D);
    s = hs.p;
    s->buffer = (int *)buf;
    n = hn.v;
    if (buf == 0)
        return -1;
    s->capacity = n;
    g_MovieFrameTicks = (int)(90000.0f / sceDisplayGetFramePerSec() * 2.0f);
    return 0;
}
