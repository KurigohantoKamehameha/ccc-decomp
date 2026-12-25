#include "game/movie_audio.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"
#include "game/movie_globals.h"
#include "game/movie_playback.h"
#include "game/movie_sync_funcs.h"

extern "C" {
int sceKernelDeleteSema(int);
int sceKernelSignalSema(int, int);
int sceKernelWaitSema(int, int, int);
int sceKernelDelayThread(unsigned int);
int func_0899A090(int);
int sceKernelExitThread(int);
extern int D_08A2A170;
extern int func_08999F68(int, int, int, void *);
int func_08999EF8(int, int);
int sceKernelCreateSema(const char *, int, int, int, void *);
extern const char D_08A1D3B8[1];
extern const char D_08A1D3C8[1];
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
    if (((void **)movieAudio->buffers)) {
        for (i = 0; i < movieAudio->bufferCount; i++) {
            if (((void **)movieAudio->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers)[i]);
                ((void **)movieAudio->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers));
        movieAudio->buffers = (void *)0;
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieAudio->times));
        movieAudio->times = (void *)0;
    }
    for (i = 0; i < 2; i++) {
        if (g_MovieAudioOutput[i]) {
            Heap_FreeOrFail(Heap_Get(3), g_MovieAudioOutput[i]);
            g_MovieAudioOutput[i] = 0;
        }
    }
    return 0;
}

void MovieAudio_GetWriteBuffer(void *movieAudio, unsigned int *outBuffer)
{
    int freeCount;
    freeCount = MovieAudio_GetFreeCount((MovieAudio *)movieAudio);
    if (!(freeCount < 1)) {
        *outBuffer =
            *((unsigned int *)((*((int *)(((int)movieAudio) + 4))) + ((*((int *)(((int)movieAudio) + 0xc))) * 4)));
    } else {
        goto dummy_label_317092;
    dummy_label_317092:;
        *outBuffer = 0;
    }
    goto dummy_label_379181;
dummy_label_379181:;
}

unsigned int MovieAudio_SetTime(int movieAudio, int time)
{
    unsigned int result;
    result = 0;
    if (time == (-1)) {
        time = (*((int *)(movieAudio + 0x24))) + g_MovieAudioTicks;
    }
    *((int *)(movieAudio + 0x24)) = time;
    *((int *)((*((int *)(movieAudio + 8))) + ((*((int *)(movieAudio + 0xc))) * 4))) = time;
    return result;
}

struct S2;
struct S3;

struct S2 {
    int times[1];
};

struct S3 {
    int value;
};

int MovieAudio_GetTime(MovieAudio *movieAudio, int *outTime)
{
    S3 *timeOut = (S3 *)outTime;
    int result;
    timeOut->value = ((S2 *)movieAudio->times)->times[movieAudio->readIndex];
    result = 0x0;
    return result;
}

int MovieAudio_Push(unsigned int *movieAudio)
{
    sceKernelWaitSema((*(int *)((char *)movieAudio + 0)), 1, 0);
    (*(int *)((char *)movieAudio + 0x14)) = (int)((*(int *)((char *)movieAudio + 0x14)) + 1);
    sceKernelSignalSema((*(int *)((char *)movieAudio + 0)), 1);
    (*(int *)((char *)movieAudio + 0xC)) =
        (int)((int)((*(int *)((char *)movieAudio + 0xC)) + 1) % (int)(*(int *)((char *)movieAudio + 0x18)));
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
    MovieSync_GetFlags((MovieSync *)movieAudio->sync, &flags);
    if ((flags & 0x20) == 0) {
        return 0;
    }
    return 0x1;
}

typedef struct X {
    int a;
    MovieAudio *c;
} X;

int MovieAudio_ThreadMain(unsigned int argc, void *argpArg)
{
    X **argp = (X **)argpArg;
    MovieAudio *movieAudio = (*argp)->c;
    MovieSync_WaitAudioStart((MovieSync *)movieAudio->sync);
    MovieSync_WaitVblank((void *)movieAudio->sync);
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
    MovieSync_SetFlag((MovieSync *)movieAudio->sync, 0x80);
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
    memcpy(g_MovieAudioOutput[D_08A2A170], src, movieAudio->bufferSize);
    movieAudio->readIndex = (movieAudio->readIndex + 1) % movieAudio->bufferCount;
    volume = 0x2500;
    if (g_MoviePlayback.skipping) {
        float ratio = (float)g_MoviePlayback.fadeFrame / 5.0f;
        float clamped = Clamp(ratio, 0.0f, 1.0f);
        volume = (int)(clamped * -9472.0f + 9472.0f);
    }
    func_08999F68(0, volume, volume, g_MovieAudioOutput[D_08A2A170]);
    D_08A2A170 ^= 1;
    return 0;
}

struct OutputCurrentView;

struct OutputCurrentView {
    int items[1];
};

int MovieAudio_OutputCurrent(MovieAudio *movieAudio)
{
    MovieAudio_Output(movieAudio, (void *)(((OutputCurrentView *)movieAudio->buffers)->items[movieAudio->readIndex]),
        ((OutputCurrentView *)movieAudio->buffers));
    return 0;
}

int MovieAudio_Init(MovieAudio *movieAudio, int size, int count, int sync)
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
    movieAudio->sema = sceKernelCreateSema(D_08A1D3B8, 0, 1, 1, 0);
    movieAudio->buffers =
        (void *)((void **)Heap_NewOrFail(Heap_Get(3), movieAudio->bufferCount * 4, 2, 0x10, D_08A1D3C8, 0x9D));
    if (!((void **)movieAudio->buffers)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieAudio->bufferCount; i++)
        ((void **)movieAudio->buffers)[i] = 0;
    for (i = 0; i < movieAudio->bufferCount; i++) {
        ((void **)movieAudio->buffers)[i] =
            Heap_NewOrFail(Heap_Get(3), movieAudio->bufferSize, 2, 0x40, D_08A1D3C8, 0x9D);
        if (!((void **)movieAudio->buffers)[i]) {
            ret = -1;
            goto fail;
        }
    }
    movieAudio->times = (void *)(Heap_NewOrFail(Heap_Get(3), movieAudio->bufferCount * 4, 2, 0x10, D_08A1D3C8, 0x9D));
    if (!((void *)movieAudio->times)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < 2; i++) {
        g_MovieAudioOutput[i] = Heap_NewOrFail(Heap_Get(3), movieAudio->bufferSize, 2, 0x10, D_08A1D3C8, 0x9D);
        if (!g_MovieAudioOutput[i])
            goto fail;
    }
    g_MovieAudioTicks = 0x1053;
    goto end;
fail:
    if (((void **)movieAudio->buffers)) {
        for (i = 0; i < movieAudio->bufferCount; i++) {
            if (((void **)movieAudio->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers)[i]);
                ((void **)movieAudio->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers));
        movieAudio->buffers = (void *)0;
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieAudio->times));
        movieAudio->times = (void *)0;
    }
    for (i = 0; i < 2; i++) {
        if (g_MovieAudioOutput[i]) {
            Heap_FreeOrFail(Heap_Get(3), g_MovieAudioOutput[i]);
            g_MovieAudioOutput[i] = 0;
        }
    }
end:
    return ret;
}
