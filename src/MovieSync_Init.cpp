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

int MovieSync_Init(MovieSync *movieSync)
{
    int r;
    movieSync->buffer = 0;
    movieSync->buffer = new (3) MovieFlags;
    if (!((MovieFlags *)movieSync->buffer))
        r = -1;
    else {
        r = Mutex_Init(((MovieFlags *)movieSync->buffer));
        if (r >= 0) {
            movieSync->flag = sceKernelCreateEventFlag(D_08A1D334, 0x200, 0, 0);
            goto done;
        }
    }
    sceKernelDeleteEventFlag(movieSync->flag);
    if (((MovieFlags *)movieSync->buffer)) {
        MovieFlags_Release(((MovieFlags *)movieSync->buffer));
        Heap_FreeOrFail(Heap_Get(3), ((MovieFlags *)movieSync->buffer));
        movieSync->buffer = 0;
    }
done:
    return r;
}
