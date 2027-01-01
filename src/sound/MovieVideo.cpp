#include "game/ref.h"
#include "game/addr.h"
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
#include "game/movie_sync.h"
#include "game/movie_stream_pair.h"

extern "C" {
extern int sceKernelClearEventFlag(int, int);
int sceKernelDeleteSema(int);
int sceKernelDeleteEventFlag(int);
extern int sceKernelWaitSema(int, int, Addr);
extern int sceKernelSignalSema(int, int);
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelExitThread(int);
}

int MovieStreamPair_Init(
    MovieStreamPair *streams, void *videoStream, MovieAu *videoAu, void *audioStream, MovieAu *audioAu)
{
    streams->videoStream = videoStream;
    streams->audioStream = audioStream;
    streams->videoAu = videoAu;
    streams->audioAu = audioAu;
    return 0;
}

int MovieVideo_ClearFrameSize(MovieVideo *movieVideo)
{
    MovieVideo_SetFrameSize(movieVideo, 0, 0);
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
    MovieVideo_SetMode(movieVideo, MOVIE_VIDEO_IN_SYNC);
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

inline REF(void) & At(REF(void) * t, int off)
{
    return *(REF(void) *)((char *)t + off);
}

int MovieVideo_Release(MovieVideo *movieVideo)
{
    int i, off;
    sceKernelDeleteSema(movieVideo->sema);
    sceKernelDeleteEventFlag(movieVideo->event);
    if (((REF(void) *)movieVideo->frames)) {
        i = 0;
        if (i < movieVideo->frameCount) {
            off = 0;
            do {
                if (At(((REF(void) *)movieVideo->frames), off)) {
                    Holder h(off, i);
                    Heap_FreeOrFail(Heap_Get(HEAP_GAME), At(((REF(void) *)movieVideo->frames), h.off));
                    REF(void) *frames = ((REF(void) *)movieVideo->frames);
                    int offset = h.off;
                    i = h.i;
                    At(frames, offset) = 0;
                    off = offset;
                }
                i++;
                off += 4;
            } while (i < movieVideo->frameCount);
        }
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieVideo->frames));
        movieVideo->frames = (void *)0;
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((void *)movieVideo->times));
        movieVideo->times = (void *)0;
    }
    return 0;
}

void MovieVideo_GetWriteBuffer(void *movieVideoArg, unsigned int *outBuffer)
{
    MovieVideo *movieVideo = (MovieVideo *)movieVideoArg;
    int freeCount = MovieVideo_GetFreeCount(movieVideo);
    if (!(freeCount < 1)) {
        *outBuffer = ((unsigned int *)movieVideo->frames)[movieVideo->writeIndex];
    } else {
        *outBuffer = 0;
        if (!outBuffer) {
        }
    }
}

int MovieVideo_SetFrameSize(MovieVideo *movieVideo, int width, int height)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    movieVideo->width = width;
    movieVideo->height = height;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

int MovieVideo_GetFrameSize(MovieVideo *movieVideo, int *outWidth, int *outHeight)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    *outWidth = movieVideo->width;
    *outHeight = movieVideo->height;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}

int MovieVideo_Push(void *movieVideoArg)
{
    MovieVideo *movieVideo = (MovieVideo *)movieVideoArg;
    int nextWrite;

    sceKernelWaitSema(movieVideo->sema, 1, 0);
    nextWrite = (movieVideo->writeIndex + 1) % movieVideo->frameCount;
    movieVideo->queued++;
    movieVideo->writeIndex = nextWrite;
    sceKernelSignalSema(movieVideo->sema, 1);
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
    MovieSync_GetFlags((MovieSync *)AS_POINTER(movieVideo->sync), &flags);
    if ((flags & MOVIE_FLAG_STREAM_END) == 0) {
        return 0;
    }
    MovieVideo_SetMode(movieVideo, MOVIE_VIDEO_DRAINING);
    return 0x1;
}

int MovieVideo_SetTime(MovieVideo *movieVideo, int time)
{
    int result = 0;
    ((int *)movieVideo->times)[movieVideo->writeIndex] = time;
    return result;
}

int MovieVideo_GetTime(MovieVideo *movieVideo, int *outTime)
{
    int result;
    *outTime = ((int *)movieVideo->times)[movieVideo->readIndex];
    result = 0;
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

int MovieVideo_ThreadMain(unsigned int argc, REF(MovieTime) * argv)
{
    MovieTime *movieTime = *argv;
    MovieVideo *movieVideo = (MovieVideo *)AS_POINTER(movieTime->video);
    MovieSync_WaitVideoStart((MovieSync *)AS_POINTER(movieVideo->sync));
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
            if (MovieVideo_GetMode(movieVideo) != MOVIE_VIDEO_EARLY) {
                MovieVideo_ShowFrame(movieVideo);
                sceKernelWaitSema(movieVideo->sema, 1, 0);
                movieVideo->queued--;
                sceKernelSignalSema(movieVideo->sema, 1);
                g_MovieShownFrames++;
            }
        } else {
            g_MovieMissedFrames++;
        }
        MovieSync_WaitVblank((void *)AS_POINTER(movieVideo->sync));
    }
    MovieSync_WaitVblank((void *)AS_POINTER(movieVideo->sync));
    Gfx_SwapBuffers();
    MovieSync_SetFlag((MovieSync *)AS_POINTER(movieVideo->sync), MOVIE_FLAG_VIDEO_END);
    sceKernelExitThread(0);
    return 0;
}

int MovieVideo_ShowFrame(MovieVideo *movieVideo)
{
    if (MovieVideo_GetMode(movieVideo) == MOVIE_VIDEO_IN_SYNC ||
        MovieVideo_GetMode(movieVideo) == MOVIE_VIDEO_DRAINING) {
        Movie_ConvertFrame(movieVideo, (void *)AS_POINTER(((int *)movieVideo->frames)[movieVideo->readIndex]));
        sceGuSync(0, 0);
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
        MovieSync_WaitVblank((void *)AS_POINTER(movieVideo->sync));
        Gfx_SwapBuffers();
    } else {
        movieVideo->readIndex = (movieVideo->readIndex + 1) % movieVideo->frameCount;
    }
    return 0;
}
