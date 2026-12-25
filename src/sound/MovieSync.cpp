#include "game/movie_sync.h"
#include "game/heap_funcs.h"
#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/mutex_funcs.h"

extern "C" {
int sceKernelCreateEventFlag(const char *, int, int, int);
extern int sceKernelDeleteEventFlag(int id);
extern int sceKernelClearEventFlag(int, int);
extern int sceKernelWaitEventFlag(int, int, int, int, int);
extern int sceKernelSetEventFlag(int, int);
extern int sceDisplayWaitVblankStart();
}

inline void *operator new(unsigned int n, int h)
{
    return Heap_NewOrFail(Heap_Get(h), n, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

inline void *operator new(unsigned int n, void *h, int l)
{
    return Heap_NewOrFail(h, n, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", l);
}

int MovieSync_Init(MovieSync *movieSync)
{
    int result;
    movieSync->buffer = 0;
    movieSync->buffer = new (3) MovieFlags;
    if (!((MovieFlags *)movieSync->buffer))
        result = -1;
    else {
        result = Mutex_Init(((MovieFlags *)movieSync->buffer));
        if (result >= 0) {
            movieSync->flag = sceKernelCreateEventFlag("control_waitFlag", 0x200, 0, 0);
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
    return result;
}

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

int MovieSync_Release(Sync *syncArg)
{
    int result = 0;
    void *buf = ((MovieSync *)syncArg)->buffer;
    if (buf != 0) {
        R<MovieSync> holder((MovieSync *)syncArg);
        MovieFlags_Release((MovieFlags *)buf);
        Heap_FreeOrFail(Heap_Get(3), holder.p->buffer);
        syncArg = (Sync *)holder.p;
        ((MovieSync *)syncArg)->buffer = 0;
    }
    sceKernelDeleteEventFlag(((MovieSync *)syncArg)->flag);
    return result;
}

int MovieSync_Clear(MovieSync *movieSync)
{
    int result = 0x0;
    sceKernelClearEventFlag(movieSync->flag, 0);
    MovieFlags_Clear((MovieFlags *)movieSync->buffer);
    return result;
}

void MovieSync_SetFlag(MovieSync *movieSync, int flag)
{
    MovieFlags_Set(movieSync->buffer, flag);
}

void MovieSync_GetFlags(MovieSync *movieSync, int *outFlags)
{
    MovieFlags_Get((MovieFlags *)movieSync->buffer, outFlags);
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
    int result = 0x0;
    sceKernelWaitEventFlag(movieSync->flag, 0x4, 0x1, 0, 0);
    return result;
}

int MovieSync_StartVideo(MovieSync *movieSync)
{
    int result = 0x0;
    MovieSync_SetFlag(movieSync, 0x4);
    sceKernelSetEventFlag(movieSync->flag, 0x4);
    return result;
}

int MovieSync_RaiseAll(MovieSync *movieSync)
{
    int result = 0x0;
    MovieSync_SetFlag(movieSync, 0xFF);
    sceKernelSetEventFlag(movieSync->flag, 0xFFFF);
    return result;
}

int MovieSync_WaitVblank(void *movieSync)
{
    int result = 0x0;
    sceDisplayWaitVblankStart();
    return result;
}
