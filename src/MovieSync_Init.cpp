#include "game/movie_flags.h"
#include "game/movie_sync.h"
#include "game/heap_funcs.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/mutex_funcs.h"
extern "C" {
extern char D_08A1D300[1];
extern char D_08A1D334[1];
int sceKernelCreateEventFlag(const char *, int, int, int);
int sceKernelDeleteEventFlag(int);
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
