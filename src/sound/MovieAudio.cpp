#include "game/ref.h"
#include "game/addr.h"
#include "game/movie_audio.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"
#include "game/movie_globals.h"
#include "game/movie_playback.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_time.h"
#include "game/movie_sync.h"

extern "C" {
int sceKernelDeleteSema(int);
int sceKernelSignalSema(int, int);
int sceKernelWaitSema(int, int, Addr);
int sceKernelDelayThread(unsigned int);
int func_0899A090(int);
int sceKernelExitThread(int);
extern int g_MovieAudioOutputIndex;
extern int func_08999F68(int, int, int, void *);
int func_08999EF8(int, int);
int sceKernelCreateSema(const char *, int, int, int, void *);
}

int MovieAudio_Reset(MovieAudio *movieAudio)
{
    g_MovieAudioPlayed = 0;
    g_MovieAudioMissed = 0;
    movieAudio->writeIndex = 0;
    movieAudio->readIndex = 0;
    movieAudio->filledCount = 0;
    return 0;
}

int MovieAudio_Release(MovieAudio *movieAudio)
{
    int i;
    sceKernelDeleteSema(movieAudio->sema);
    if (((REF(void) *)movieAudio->buffers)) {
        for (i = 0; i < movieAudio->bufferCount; i++) {
            if (((REF(void) *)movieAudio->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieAudio->buffers)[i]);
                ((REF(void) *)movieAudio->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieAudio->buffers));
        movieAudio->buffers = (void *)0;
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((void *)movieAudio->times));
        movieAudio->times = (void *)0;
    }
    for (i = 0; i < 2; i++) {
        if (g_MovieAudioOutput[i]) {
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieAudioOutput[i]);
            g_MovieAudioOutput[i] = 0;
        }
    }
    return 0;
}

void MovieAudio_GetWriteBuffer(void *movieAudioArg, unsigned int *outBuffer)
{
    MovieAudio *movieAudio = (MovieAudio *)movieAudioArg;
    int freeCount = MovieAudio_GetFreeCount(movieAudio);
    if (!(freeCount < 1)) {
        *outBuffer = ((unsigned int *)movieAudio->buffers)[movieAudio->writeIndex];
    } else {
        goto zero;
    zero:;
        *outBuffer = 0;
    }
    goto end;
end:;
}

unsigned int MovieAudio_SetTime(Addr movieAudioArg, int time)
{
    unsigned int result = 0;
    MovieAudio *movieAudio = (MovieAudio *)movieAudioArg;
    if (time == -1) {
        time = movieAudio->lastTime + g_MovieAudioTicks;
    }
    movieAudio->lastTime = time;
    ((int *)movieAudio->times)[movieAudio->writeIndex] = time;
    return result;
}

int MovieAudio_GetTime(MovieAudio *movieAudio, int *outTime)
{
    int result;
    *outTime = ((int *)movieAudio->times)[movieAudio->readIndex];
    result = 0;
    return result;
}

int MovieAudio_Push(unsigned int *movieAudioArg)
{
    MovieAudio *movieAudio = (MovieAudio *)movieAudioArg;
    sceKernelWaitSema(movieAudio->sema, 1, 0);
    movieAudio->filledCount++;
    sceKernelSignalSema(movieAudio->sema, 1);
    movieAudio->writeIndex = (movieAudio->writeIndex + 1) % movieAudio->bufferCount;
    return 0;
}

int MovieAudio_GetFreeCount(MovieAudio *movieAudio)
{
    return (movieAudio->bufferCount - movieAudio->filledCount);
}

int MovieAudio_GetCount(MovieAudio *movieAudio)
{
    return movieAudio->filledCount;
}

int MovieAudio_IsEnd(MovieAudio *movieAudio)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)AS_POINTER(movieAudio->sync), &flags);
    if ((flags & MOVIE_FLAG_STREAM_END) == 0) {
        return 0;
    }
    return 0x1;
}

int MovieAudio_ThreadMain(unsigned int argc, void *argpArg)
{
    REF(MovieTime) *argp = (REF(MovieTime) *)argpArg;
    MovieAudio *movieAudio = (MovieAudio *)AS_POINTER((*argp)->audio);
    MovieSync_WaitAudioStart((MovieSync *)AS_POINTER(movieAudio->sync));
    MovieSync_WaitVblank((void *)AS_POINTER(movieAudio->sync));
    for (;;) {
        if (MovieAudio_IsEnd(movieAudio) && !MovieAudio_GetCount(movieAudio))
            break;
        if (MovieAudio_GetCount(movieAudio) > 0) {
            MovieAudio_OutputCurrent(movieAudio);
            sceKernelWaitSema(movieAudio->sema, 1, 0);
            movieAudio->filledCount--;
            sceKernelSignalSema(movieAudio->sema, 1);
            g_MovieAudioPlayed++;
        } else {
            g_MovieAudioMissed++;
            sceKernelDelayThread(1000);
        }
    }
    while (func_0899A090(0))
        sceKernelDelayThread(1000);
    MovieSync_SetFlag((MovieSync *)AS_POINTER(movieAudio->sync), MOVIE_FLAG_AUDIO_END);
    sceKernelExitThread(0);
    return 0;
}

template <class T> static inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int MovieAudio_Output(MovieAudio *movieAudio, void *src, void *arg2)
{
    int volume;
    memcpy(g_MovieAudioOutput[g_MovieAudioOutputIndex], src, movieAudio->bufferSize);
    movieAudio->readIndex = (movieAudio->readIndex + 1) % movieAudio->bufferCount;
    volume = 0x2500;
    if (g_MoviePlayback.skipping) {
        float ratio = (float)g_MoviePlayback.fadeFrame / 5.0f;
        float clamped = Clamp(ratio, 0.0f, 1.0f);
        volume = (int)(clamped * -9472.0f + 9472.0f);
    }
    func_08999F68(0, volume, volume, g_MovieAudioOutput[g_MovieAudioOutputIndex]);
    g_MovieAudioOutputIndex ^= 1;
    return 0;
}

int MovieAudio_OutputCurrent(MovieAudio *movieAudio)
{
    MovieAudio_Output(movieAudio, ((REF(void) *)movieAudio->buffers)[movieAudio->readIndex], movieAudio->buffers);
    return 0;
}

int MovieAudio_Init(MovieAudio *movieAudio, int size, int count, Addr sync)
{
    int i;
    int ret;
    movieAudio->buffers = (void *)0;
    movieAudio->times = (void *)0;
    movieAudio->bufferSize = size;
    movieAudio->bufferCount = count;
    movieAudio->sync = sync;
    g_MovieAudioOutput[0] = 0;
    g_MovieAudioOutput[1] = 0;
    ret = 0;
    if (func_08999EF8(0, 0x800)) {
        ret = -1;
        goto fail;
    }
    movieAudio->sema = sceKernelCreateSema("sound_lockSema", 0, 1, 1, 0);
    movieAudio->buffers = (void *)((REF(void) *)Heap_NewOrFail(
        Heap_Get(HEAP_GAME), movieAudio->bufferCount * 4, 2, 0x10, HEAP_FILE, 0x9D));
    if (!((REF(void) *)movieAudio->buffers)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieAudio->bufferCount; i++)
        ((REF(void) *)movieAudio->buffers)[i] = 0;
    for (i = 0; i < movieAudio->bufferCount; i++) {
        ((REF(void) *)movieAudio->buffers)[i] =
            Heap_NewOrFail(Heap_Get(HEAP_GAME), movieAudio->bufferSize, 2, 0x40, HEAP_FILE, 0x9D);
        if (!((REF(void) *)movieAudio->buffers)[i]) {
            ret = -1;
            goto fail;
        }
    }
    movieAudio->times =
        (void *)(Heap_NewOrFail(Heap_Get(HEAP_GAME), movieAudio->bufferCount * 4, 2, 0x10, HEAP_FILE, 0x9D));
    if (!((void *)movieAudio->times)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < 2; i++) {
        g_MovieAudioOutput[i] = Heap_NewOrFail(Heap_Get(HEAP_GAME), movieAudio->bufferSize, 2, 0x10, HEAP_FILE, 0x9D);
        if (!g_MovieAudioOutput[i])
            goto fail;
    }
    g_MovieAudioTicks = 0x1053;
    goto end;
fail:
    if (((REF(void) *)movieAudio->buffers)) {
        for (i = 0; i < movieAudio->bufferCount; i++) {
            if (((REF(void) *)movieAudio->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieAudio->buffers)[i]);
                ((REF(void) *)movieAudio->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((REF(void) *)movieAudio->buffers));
        movieAudio->buffers = (void *)0;
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ((void *)movieAudio->times));
        movieAudio->times = (void *)0;
    }
    for (i = 0; i < 2; i++) {
        if (g_MovieAudioOutput[i]) {
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), g_MovieAudioOutput[i]);
            g_MovieAudioOutput[i] = 0;
        }
    }
end:
    return ret;
}
