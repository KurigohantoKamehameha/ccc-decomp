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

int MovieAudio_Init(struct MovieAudio *a, int size, int count, int x)
{
    int i;
    int ret;
    a->buffers = (void *)(0);
    a->times = (void *)(0);
    a->bufferSize = size;
    a->bufferCount = count;
    a->sync = x;
    g_MovieAudioOutput[0] = 0;
    g_MovieAudioOutput[1] = 0;
    ret = 0;
    if (func_08999EF8(0, 0x800)) {
        ret = -1;
        goto fail;
    }
    a->sema = sceKernelCreateSema(D_08A1D3B8, 0, 1, 1, 0);
    a->buffers = (void *)((void **)Heap_NewOrFail(Heap_Get(3), a->bufferCount * 4, 2, 0x10, D_08A1D3C8, 0x9D));
    if (!((void **)a->buffers)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < a->bufferCount; i++)
        ((void **)a->buffers)[i] = 0;
    for (i = 0; i < a->bufferCount; i++) {
        ((void **)a->buffers)[i] = Heap_NewOrFail(Heap_Get(3), a->bufferSize, 2, 0x40, D_08A1D3C8, 0x9D);
        if (!((void **)a->buffers)[i]) {
            ret = -1;
            goto fail;
        }
    }
    a->times = (void *)(Heap_NewOrFail(Heap_Get(3), a->bufferCount * 4, 2, 0x10, D_08A1D3C8, 0x9D));
    if (!((void *)a->times)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < 2; i++) {
        g_MovieAudioOutput[i] = Heap_NewOrFail(Heap_Get(3), a->bufferSize, 2, 0x10, D_08A1D3C8, 0x9D);
        if (!g_MovieAudioOutput[i])
            goto fail;
    }
    g_MovieAudioTicks = 0x1053;
    goto end;
fail:
    if (((void **)a->buffers)) {
        for (i = 0; i < a->bufferCount; i++) {
            if (((void **)a->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)a->buffers)[i]);
                ((void **)a->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)a->buffers));
        a->buffers = (void *)(0);
    }
    if (((void *)a->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)a->times));
        a->times = (void *)(0);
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
