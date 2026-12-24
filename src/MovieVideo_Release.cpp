#include "game/movie_video.h"
#include "game/heap_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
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

int MovieVideo_Release(MovieVideo *movieVideo)
{
    int i, off;
    sceKernelDeleteSema(movieVideo->sema);
    sceKernelDeleteEventFlag(movieVideo->event);
    if (((void **)movieVideo->frames)) {
        i = 0;
        if (i < movieVideo->frameCount) {
            off = 0;
            do {
                if (At(((void **)movieVideo->frames), off)) {
                    Holder h(off, i);
                    Heap_FreeOrFail(Heap_Get(3), At(((void **)movieVideo->frames), h.off));
                    void **t = ((void **)movieVideo->frames);
                    int o = h.off;
                    i = h.i;
                    At(t, o) = 0;
                    off = o;
                }
                i++;
                off += 4;
            } while (i < movieVideo->frameCount);
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames));
        movieVideo->frames = (void *)(0);
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieVideo->times));
        movieVideo->times = (void *)(0);
    }
    return 0;
}
