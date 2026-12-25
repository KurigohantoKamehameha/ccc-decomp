#include "game/movie_sync.h"
#include "game/heap_funcs.h"
#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/mutex_funcs.h"

extern "C" {
extern char D_08A1D300[1];
extern char D_08A1D334[1];
int sceKernelCreateEventFlag(const char *, int, int, int);
int sceKernelDeleteEventFlag(int);
extern int sceKernelDeleteEventFlag(int id);
extern int sceKernelClearEventFlag(int, int);
extern int sceKernelWaitEventFlag(int, int, int, int, int);
extern int sceKernelSetEventFlag(int, int);
extern int sceDisplayWaitVblankStart();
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

struct Sync {
    int flag;
    void *buf;
};

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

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

int MovieSync_Clear(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelClearEventFlag(movieSync->flag, 0);
    MovieFlags_Clear((MovieFlags *)movieSync->buffer);
    return ret;
}

void MovieSync_SetFlag(MovieSync *movieSync, int arg1)
{
    MovieFlags_Set(movieSync->buffer, arg1);
}

void MovieSync_GetFlags(MovieSync *movieSync, int *arg1)
{
    MovieFlags_Get((MovieFlags *)movieSync->buffer, arg1);
}

void MovieSync_WaitAudioStart(MovieSync *movieSync)
{
    sceKernelWaitEventFlag(movieSync->flag, 0x8, 0x1, 0, 0);
}

void MovieSync_StartAudio(MovieSync *movieSync)
{
    MovieSync_SetFlag(movieSync, 0x8);
    sceKernelSetEventFlag(movieSync->flag, 0x8);
}

int MovieSync_WaitVideoStart(MovieSync *movieSync)
{
    int ret = 0x0;
    sceKernelWaitEventFlag(movieSync->flag, 0x4, 0x1, 0, 0);
    return ret;
}

int MovieSync_StartVideo(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0x4);
    sceKernelSetEventFlag(movieSync->flag, 0x4);
    return ret;
}

int MovieSync_RaiseAll(MovieSync *movieSync)
{
    int ret = 0x0;
    MovieSync_SetFlag(movieSync, 0xFF);
    sceKernelSetEventFlag(movieSync->flag, 0xFFFF);
    return ret;
}

int MovieSync_WaitVblank(void *arg0)
{
    int ret = 0x0;
    sceDisplayWaitVblankStart();
    return ret;
}
