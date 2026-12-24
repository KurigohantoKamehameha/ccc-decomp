#include "game/movie_video.h"

extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
int sceKernelDeleteSema(int);
int sceKernelDeleteEventFlag(int);
}

struct Holder {
    int off;
    int i;

    Holder(int o, int k)
    {
        i = k;
        off = o;
    }
};

inline void *&At(void **t, int off)
{
    return *(void **)((char *)t + off);
}

extern "C" int MovieVideo_Release(MovieVideo *s)
{
    int i, off;
    sceKernelDeleteSema(s->sema);
    sceKernelDeleteEventFlag(s->event);
    if (((void **)s->frames)) {
        i = 0;
        if (i < s->frameCount) {
            off = 0;
            do {
                if (At(((void **)s->frames), off)) {
                    Holder h(off, i);
                    Heap_FreeOrFail(Heap_Get(3), At(((void **)s->frames), h.off));
                    void **t = ((void **)s->frames);
                    int o = h.off;
                    i = h.i;
                    At(t, o) = 0;
                    off = o;
                }
                i++;
                off += 4;
            } while (i < s->frameCount);
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)s->frames));
        s->frames = (void *)(0);
    }
    if (((void *)s->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)s->times));
        s->times = (void *)(0);
    }
    return 0;
}
