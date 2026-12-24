#include "game/movie_audio.h"

extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void Heap_FreeOrFail(void *, void *);
int func_08999EF8(int, int);
int sceKernelCreateSema(const char *, int, int, int, void *);
extern const char D_08A1D3B8[1], D_08A1D3C8[1];
extern void *g_MovieAudioOutput[2];
extern int g_MovieAudioTicks;

int MovieAudio_Init(MovieAudio *movieAudio, int size, int count, int x)
{
    int i;
    int ret;
    movieAudio->buffers = (void *)(0);
    movieAudio->times = (void *)(0);
    movieAudio->bufferSize = size;
    movieAudio->bufferCount = count;
    movieAudio->sync = x;
    g_MovieAudioOutput[0] = 0;
    g_MovieAudioOutput[1] = 0;
    ret = 0;
    if (func_08999EF8(0, 0x800)) {
        ret = -1;
        goto fail;
    }
    movieAudio->sema = sceKernelCreateSema(D_08A1D3B8, 0, 1, 1, 0);
    movieAudio->buffers = (void *)((void **)Heap_NewOrFail(Heap_Get(3), movieAudio->bufferCount * 4, 2, 0x10, D_08A1D3C8, 0x9D));
    if (!((void **)movieAudio->buffers)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieAudio->bufferCount; i++)
        ((void **)movieAudio->buffers)[i] = 0;
    for (i = 0; i < movieAudio->bufferCount; i++) {
        ((void **)movieAudio->buffers)[i] = Heap_NewOrFail(Heap_Get(3), movieAudio->bufferSize, 2, 0x40, D_08A1D3C8, 0x9D);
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
        movieAudio->buffers = (void *)(0);
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieAudio->times));
        movieAudio->times = (void *)(0);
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
}
