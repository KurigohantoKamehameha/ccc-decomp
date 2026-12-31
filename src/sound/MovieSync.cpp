#include "game/ref.h"
#include "game/addr.h"
#include "game/movie_sync.h"
#include "game/heap_funcs.h"
#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/mutex_funcs.h"
#include "game/new_size.h"

extern "C" {
int sceKernelCreateEventFlag(const char *, int, int, Addr);
extern int sceKernelDeleteEventFlag(int id);
extern int sceKernelClearEventFlag(int, int);
extern int sceKernelWaitEventFlag(int, int, int, Addr, Addr);
extern int sceKernelSetEventFlag(int, int);
extern int sceDisplayWaitVblankStart();
}

inline void *operator new(NewSize n, int h)
{
    return Heap_NewOrFail(Heap_Get(h), n, 2, 0x10, HEAP_FILE, 0x9D);
}

inline void *operator new(NewSize n, void *h, int l)
{
    return Heap_NewOrFail(h, n, 2, 0x10, HEAP_FILE, l);
}

int MovieSync_Init(MovieSync *movieSync)
{
    int result;
    movieSync->flags = 0;
    movieSync->flags = new (HEAP_GAME) MovieFlags;
    if (!((MovieFlags *)movieSync->flags))
        result = -1;
    else {
        result = Mutex_Init(((MovieFlags *)movieSync->flags));
        if (result >= 0) {
            movieSync->eventFlag = sceKernelCreateEventFlag("control_waitFlag", 0x200, 0, 0);
            goto done;
        }
    }
    sceKernelDeleteEventFlag(movieSync->eventFlag);
    if (((MovieFlags *)movieSync->flags)) {
        MovieFlags_Release(((MovieFlags *)movieSync->flags));
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((MovieFlags *)movieSync->flags));
        movieSync->flags = 0;
    }
done:
    return result;
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

int MovieSync_Release(Sync *syncArg)
{
    int result = 0;
    void *buf = ((MovieSync *)syncArg)->flags;
    if (buf != 0) {
        R<MovieSync> holder((MovieSync *)syncArg);
        MovieFlags_Release((MovieFlags *)buf);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), holder.p->flags);
        syncArg = (Sync *)holder.p;
        ((MovieSync *)syncArg)->flags = 0;
    }
    sceKernelDeleteEventFlag(((MovieSync *)syncArg)->eventFlag);
    return result;
}

int MovieSync_Clear(MovieSync *movieSync)
{
    int result = 0x0;
    sceKernelClearEventFlag(movieSync->eventFlag, 0);
    MovieFlags_Clear((MovieFlags *)movieSync->flags);
    return result;
}

void MovieSync_SetFlag(MovieSync *movieSync, int flag)
{
    MovieFlags_Set(movieSync->flags, flag);
}

void MovieSync_GetFlags(MovieSync *movieSync, int *outFlags)
{
    MovieFlags_Get((MovieFlags *)movieSync->flags, outFlags);
}

void MovieSync_WaitAudioStart(MovieSync *movieSync)
{
    sceKernelWaitEventFlag(movieSync->eventFlag, MOVIE_FLAG_AUDIO_START, 0x1, 0, 0);
}

void MovieSync_StartAudio(MovieSync *movieSync)
{
    MovieSync_SetFlag(movieSync, MOVIE_FLAG_AUDIO_START);
    sceKernelSetEventFlag(movieSync->eventFlag, MOVIE_FLAG_AUDIO_START);
}

int MovieSync_WaitVideoStart(MovieSync *movieSync)
{
    int result = 0x0;
    sceKernelWaitEventFlag(movieSync->eventFlag, MOVIE_FLAG_VIDEO_START, 0x1, 0, 0);
    return result;
}

int MovieSync_StartVideo(MovieSync *movieSync)
{
    int result = 0x0;
    MovieSync_SetFlag(movieSync, MOVIE_FLAG_VIDEO_START);
    sceKernelSetEventFlag(movieSync->eventFlag, MOVIE_FLAG_VIDEO_START);
    return result;
}

int MovieSync_RaiseAll(MovieSync *movieSync)
{
    int result = 0x0;
    MovieSync_SetFlag(movieSync, MOVIE_FLAG_STOP_ALL);
    sceKernelSetEventFlag(movieSync->eventFlag, 0xFFFF);
    return result;
}

int MovieSync_WaitVblank(void *movieSync)
{
    int result = 0x0;
    sceDisplayWaitVblankStart();
    return result;
}
