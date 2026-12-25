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
    int *var_s0;
    int *var_s1;
    int *var_s2;
    int temp_a0;
    int var_s3;

    var_s3 = 0;
    var_s2 = (int *)&g_At3Threads;
    var_s1 = (int *)&g_At3StreamBuffers;
    var_s0 = (int *)&g_At3OutputBuffers;
    do {
        temp_a0 = *var_s2;
        if (temp_a0 > 0) {
            sceKernelWaitThreadEnd(temp_a0, 0);
        }
        if (*var_s1 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s1));
            *var_s1 = 0;
        }
        if (*var_s0 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s0));
            *var_s0 = 0;
        }
        var_s3 += 1;
        var_s2 = (int *)((signed char *)var_s2 + 4);
        var_s1 = (int *)((signed char *)var_s1 + 4);
        var_s0 = (int *)((signed char *)var_s0 + 4);
    } while (var_s3 < 2);
    return 0;
}

int At3_IsValidChannel(int i)
{
    if (i >= 0 && i < 2)
        return 1;
    return 0;
}

int At3_IsPlaying(int i)
{
    if (!At3_IsValidChannel(i))
        return 0;
    return g_At3Playing[i] != 0;
}

template <class T> static inline void Clamp(T &v, const T &lo, const T &hi)
{
    if (v < lo)
        v = lo;
    else if (hi < v)
        v = hi;
}

void At3_SetVolume(int i, int v)
{
    if (At3_IsPlaying(i)) {
        Clamp(v, 0, 0x7F);
        g_At3Volumes[i] = v;
    }
}

int At3_GetState(int i)
{
    return g_At3States[i];
}

unsigned char At3_IsFinished(int i)
{
    return g_At3Finished[i];
}

void At3_UpdateDelay(int i)
{
    if (g_At3Delays[i] > 0)
        g_At3Delays[i]--;
}
