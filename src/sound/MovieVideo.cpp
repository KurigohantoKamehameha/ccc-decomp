#include "game/movie_video.h"
#include "game/gfx_funcs.h"
#include "game/heap_funcs.h"
#include "game/movie_funcs.h"
#include "game/movie_globals.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_time.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
extern int sceKernelClearEventFlag(int, int);
int sceKernelDeleteSema(int);
int sceKernelDeleteEventFlag(int);
extern int sceKernelWaitSema(int, int, int);
extern int sceKernelSignalSema(int, int);
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelExitThread(int);
}

int MovieVideo_SetSize(MovieVideo *movieVideo, int p1, int p2, int p3, int p4)
{
    movieVideo->sema = p1;
    movieVideo->frames = (void *)(p3);
    movieVideo->event = p2;
    movieVideo->frameBuffer = (void *)(p4);
    return 0;
}

int MovieVideo_ClearWindow(MovieVideo *movieVideo)
{
    MovieVideo_SetWindow(movieVideo, 0, 0);
    return 0;
}

int MovieVideo_Reset(MovieVideo *movieVideo)
{
    g_MovieShownFrames = 0;
    g_MovieMissedFrames = 0;
    movieVideo->writeIndex = 0;
    movieVideo->readIndex = 0;
    movieVideo->queued = 0;
    movieVideo->scale = 0x1;
    MovieVideo_SetMode(movieVideo, 0x1);
    sceKernelClearEventFlag(movieVideo->event, 0);
    return 0;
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

void MovieVideo_GetWriteBuffer(void *param_1, unsigned int *param_2)
{
    int iVar1;
    iVar1 = MovieVideo_GetFreeCount((MovieVideo *)param_1);
    if (!(iVar1 < 1)) {
        *param_2 = *((unsigned int *)((*((int *)(((int)param_1) + 8))) + ((*((int *)(((int)param_1) + 0x14))) * 4)));
    } else {
        *param_2 = 0;
        if (!param_2) {
        }
    }
}

int MovieVideo_SetWindow(MovieVideo *movieVideo, int p1, int p2)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    movieVideo->windowX = p1;
    movieVideo->windowY = p2;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

struct S2;
struct S3;

struct S2 {
    int value;
};

struct S3 {
    int value;
};

int MovieVideo_GetWindow(MovieVideo *movieVideo, int *p1, int *p2)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    ((S2 *)p1)->value = movieVideo->windowX;
    ((S3 *)p2)->value = movieVideo->windowY;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

int MovieVideo_Push(void *arg0)
{
    int temp_hi;

    sceKernelWaitSema((*(int *)((char *)arg0 + 0)), 1, 0);
    temp_hi = (int)((*(int *)((char *)arg0 + 0x14)) + 1) % (int)(*(int *)((char *)arg0 + 0x20));
    (*(int *)((char *)arg0 + 0x1C)) = (int)((*(int *)((char *)arg0 + 0x1C)) + 1);
    (*(int *)((char *)arg0 + 0x14)) = temp_hi;
    sceKernelSignalSema((*(int *)((char *)arg0 + 0)), 1);
    return 0;
}

int MovieVideo_GetFreeCount(MovieVideo *movieVideo)
{
    return (movieVideo->frameCount - movieVideo->queued);
}

int MovieVideo_GetCount(MovieVideo *movieVideo)
{
    return movieVideo->queued;
}

int MovieVideo_IsEnd(MovieVideo *movieVideo)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieVideo->thread, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    MovieVideo_SetMode(movieVideo, 0xFF);
    return 0x1;
}

struct SetTimeView;

struct SetTimeView {
    int times[1];
};

int MovieVideo_SetTime(MovieVideo *movieVideo, int p1)
{
    int ret = 0x0;
    ((SetTimeView *)movieVideo->times)->times[movieVideo->writeIndex] = p1;
    return ret;
}

struct GetTimeView;

struct GetTimeView {
    int times[1];
};

int MovieVideo_GetTime(MovieVideo *movieVideo, int *p1Arg)
{
    S3 *p1 = (S3 *)p1Arg;
    int ret;
    p1->value = ((GetTimeView *)movieVideo->times)->times[movieVideo->readIndex];
    ret = 0x0;
    return ret;
}

int MovieVideo_SetMode(MovieVideo *movieVideo, int p1)
{
    movieVideo->mode = p1;
    return 0;
}

int MovieVideo_GetMode(MovieVideo *movieVideo)
{
    return movieVideo->mode;
}

void MovieVideo_ClearPause(MovieVideo *movieVideo)
{
    sceKernelClearEventFlag(movieVideo->event, 0);
}

struct Info {
    int size;
    char name[32];
    int attr;
    int init;
    int cur;
    int nwait;
};

extern "C" {
int sceKernelReferEventFlagStatus(int, struct Info *);
}

int MovieVideo_IsPaused(MovieVideo *movieVideo)
{
    struct Info info;
    int r;
    info.size = sizeof(info);
    r = 0;
    sceKernelReferEventFlagStatus(movieVideo->event, &info);
    if (info.cur == 1)
        r = 1;
    return r;
}

int MovieVideo_ThreadMain(unsigned int argc, MovieTime **argv)
{
    MovieTime *movieTime = *argv;
    MovieVideo *movieVideo = (MovieVideo *)movieTime->video;
    MovieSync_WaitVideoStart((MovieSync *)movieVideo->thread);
    sceGuDisplay(1);
    for (;;) {
        if (MovieVideo_IsEnd(movieVideo) && !MovieVideo_GetCount(movieVideo))
            break;
        if (MovieVideo_IsPaused(movieVideo) == 1) {
            sceKernelDelayThread(1000000);
            MovieVideo_ClearPause(movieVideo);
        }
        MovieVideo_SetMode(movieVideo, MovieTime_CompareAv(movieTime));
        if (MovieVideo_GetCount(movieVideo) > 0) {
            if (MovieVideo_GetMode(movieVideo) != 4) {
                MovieVideo_ShowFrame(movieVideo);
                sceKernelWaitSema(movieVideo->sema, 1, 0);
                movieVideo->queued--;
                sceKernelSignalSema(movieVideo->sema, 1);
                g_MovieShownFrames++;
            }
        } else {
            g_MovieMissedFrames++;
        }
        MovieSync_WaitVblank((void *)movieVideo->thread);
    }
    MovieSync_WaitVblank((void *)movieVideo->thread);
    Gfx_SwapBuffers();
    MovieSync_SetFlag((MovieSync *)movieVideo->thread, 0x40);
    sceKernelExitThread(0);
    return 0;
}

int MovieVideo_ShowFrame(MovieVideo *movieVideo)
{
    if (MovieVideo_GetMode(movieVideo) == 1 || MovieVideo_GetMode(movieVideo) == 0xFF) {
        Movie_ConvertFrame(movieVideo, (void *)(((int *)movieVideo->frames)[movieVideo->readIndex]));
        sceGuSync(0, 0);
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
        MovieSync_WaitVblank((void *)movieVideo->thread);
        Gfx_SwapBuffers();
    } else {
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
    }
    return 0;
}
