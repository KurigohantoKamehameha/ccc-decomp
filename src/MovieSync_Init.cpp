#include "game/movie_flags.h"
#include "game/movie_sync.h"
extern "C" {
extern char D_08A1D300[1];
extern char D_08A1D334[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void Heap_FreeOrFail(void *, void *);
int Mutex_Init(MovieFlags *);
void MovieFlags_Release(MovieFlags *);
int sceKernelCreateEventFlag(const char *, int, int, int);
int sceKernelDeleteEventFlag(int);
int MovieSync_Init(MovieSync *o);
}

inline void *operator new(unsigned int n, int h)
{
    return Heap_NewOrFail(Heap_Get(h), n, 2, 0x10, D_08A1D300, 0x9D);
}

inline void *operator new(unsigned int n, void *h, int l)
{
    return Heap_NewOrFail(h, n, 2, 0x10, D_08A1D300, l);
}

int MovieSync_Init(MovieSync *o)
{
    int r;
    o->buffer = 0;
    o->buffer = new (3) MovieFlags;
    if (!((MovieFlags *)o->buffer))
        r = -1;
    else {
        r = Mutex_Init(((MovieFlags *)o->buffer));
        if (r >= 0) {
            o->flag = sceKernelCreateEventFlag(D_08A1D334, 0x200, 0, 0);
            goto done;
        }
    }
    sceKernelDeleteEventFlag(o->flag);
    if (((MovieFlags *)o->buffer)) {
        MovieFlags_Release(((MovieFlags *)o->buffer));
        Heap_FreeOrFail(Heap_Get(3), ((MovieFlags *)o->buffer));
        o->buffer = 0;
    }
done:
    return r;
}
