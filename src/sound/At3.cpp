#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/heap_funcs.h"

extern "C" {
extern const char D_089BE830[1];
int sceKernelWaitThreadEnd(int, int);
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE830, 0x9D);
}

int At3_Init(void)
{
    for (int i = 0; i < 2; i++) {
        g_At3StreamBuffers[i] = New(0x20002, 0x40);
        g_At3OutputBuffers[i] = New(0x8038, 0x10);
    }
    for (int k = 0; k < 2; k++) {
        g_At3Playing[k] = 0;
        g_At3Stopping[k] = 0;
        g_At3Volumes[k] = 0;
        g_At3Positions[k] = 0;
        g_At3States[k] = 0;
    }
    return 0;
}

int At3_Shutdown(void)
{
    int *outputPtr;
    int *streamPtr;
    int *threadPtr;
    int thread;
    int index;

    index = 0;
    threadPtr = (int *)&g_At3Threads;
    streamPtr = (int *)&g_At3StreamBuffers;
    outputPtr = (int *)&g_At3OutputBuffers;
    do {
        thread = *threadPtr;
        if (thread > 0) {
            sceKernelWaitThreadEnd(thread, 0);
        }
        if (*streamPtr != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*streamPtr));
            *streamPtr = 0;
        }
        if (*outputPtr != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*outputPtr));
            *outputPtr = 0;
        }
        index += 1;
        threadPtr = (int *)((signed char *)threadPtr + 4);
        streamPtr = (int *)((signed char *)streamPtr + 4);
        outputPtr = (int *)((signed char *)outputPtr + 4);
    } while (index < 2);
    return 0;
}

int At3_IsValidChannel(int channel)
{
    if (channel >= 0 && channel < 2)
        return 1;
    return 0;
}

int At3_IsPlaying(int channel)
{
    if (!At3_IsValidChannel(channel))
        return 0;
    return g_At3Playing[channel] != 0;
}

template <class T> static inline void Clamp(T &v, const T &lo, const T &hi)
{
    if (v < lo)
        v = lo;
    else if (hi < v)
        v = hi;
}

void At3_SetVolume(int channel, int volume)
{
    if (At3_IsPlaying(channel)) {
        Clamp(volume, 0, 0x7F);
        g_At3Volumes[channel] = volume;
    }
}

int At3_GetState(int channel)
{
    return g_At3States[channel];
}

unsigned char At3_IsFinished(int channel)
{
    return g_At3Finished[channel];
}

void At3_UpdateDelay(int channel)
{
    if (g_At3Delays[channel] > 0)
        g_At3Delays[channel]--;
}
