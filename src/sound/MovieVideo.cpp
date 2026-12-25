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

int MovieVideo_SetSize(MovieVideo *movieVideo, int sema, int event, int frames, int frameBuffer)
{
    movieVideo->sema = sema;
    movieVideo->frames = (void *)frames;
    movieVideo->event = event;
    movieVideo->frameBuffer = (void *)frameBuffer;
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
                    void **frames = ((void **)movieVideo->frames);
                    int offset = h.off;
                    i = h.i;
                    At(frames, offset) = 0;
                    off = offset;
                }
                i++;
                off += 4;
            } while (i < movieVideo->frameCount);
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames));
        movieVideo->frames = (void *)0;
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieVideo->times));
        movieVideo->times = (void *)0;
    }
    return 0;
}

void MovieVideo_GetWriteBuffer(void *movieVideo, unsigned int *outBuffer)
{
    int freeCount;
    freeCount = MovieVideo_GetFreeCount((MovieVideo *)movieVideo);
    if (!(freeCount < 1)) {
        *outBuffer =
            *((unsigned int *)((*((int *)(((int)movieVideo) + 8))) + ((*((int *)(((int)movieVideo) + 0x14))) * 4)));
    } else {
        *outBuffer = 0;
        if (!outBuffer) {
        }
    }
}

int MovieVideo_SetWindow(MovieVideo *movieVideo, int windowX, int windowY)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    movieVideo->windowX = windowX;
    movieVideo->windowY = windowY;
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

int MovieVideo_GetWindow(MovieVideo *movieVideo, int *outX, int *outY)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    ((S2 *)outX)->value = movieVideo->windowX;
    ((S3 *)outY)->value = movieVideo->windowY;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

int MovieVideo_Push(void *movieVideo)
{
    int nextWrite;

    sceKernelWaitSema((*(int *)((char *)movieVideo + 0)), 1, 0);
    nextWrite = (int)((*(int *)((char *)movieVideo + 0x14)) + 1) % (int)(*(int *)((char *)movieVideo + 0x20));
    (*(int *)((char *)movieVideo + 0x1C)) = (int)((*(int *)((char *)movieVideo + 0x1C)) + 1);
    (*(int *)((char *)movieVideo + 0x14)) = nextWrite;
    sceKernelSignalSema((*(int *)((char *)movieVideo + 0)), 1);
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
    int flags;
    MovieSync_GetFlags((MovieSync *)movieVideo->thread, &flags);
    if ((flags & 0x20) == 0) {
        return 0;
    }
    MovieVideo_SetMode(movieVideo, 0xFF);
    return 0x1;
}

struct SetTimeView;

struct SetTimeView {
    int times[1];
};

int MovieVideo_SetTime(MovieVideo *movieVideo, int time)
{
    int result = 0x0;
    ((SetTimeView *)movieVideo->times)->times[movieVideo->writeIndex] = time;
    return result;
}

struct GetTimeView;

struct GetTimeView {
    int times[1];
};

int MovieVideo_GetTime(MovieVideo *movieVideo, int *outTime)
{
    S3 *timeOut = (S3 *)outTime;
    int result;
    timeOut->value = ((GetTimeView *)movieVideo->times)->times[movieVideo->readIndex];
    result = 0x0;
    return result;
}

int MovieVideo_SetMode(MovieVideo *movieVideo, int mode)
{
    movieVideo->mode = mode;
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
    int paused;
    info.size = sizeof(info);
    paused = 0;
    sceKernelReferEventFlagStatus(movieVideo->event, &info);
    if (info.cur == 1)
        paused = 1;
    return paused;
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
