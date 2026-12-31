#include "game/addr.h"
#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/heap_funcs.h"
#include "game/sound.h"

extern "C" {
int sceKernelWaitThreadEnd(int, Addr);
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(HEAP_SOUND), n, 2, align, HEAP_FILE, 0x9D);
}

int At3_Init(void)
{
    for (int i = 0; i < SOUND_CHANNEL_COUNT; i++) {
        g_At3StreamBuffers[i] = New(0x20002, 0x40);
        g_At3OutputBuffers[i] = New(0x8038, 0x10);
    }
    for (int k = 0; k < SOUND_CHANNEL_COUNT; k++) {
        g_At3Playing[k] = 0;
        g_At3Stopping[k] = 0;
        g_At3Volumes[k] = 0;
        g_At3Positions[k] = 0;
        g_At3States[k] = AT3_IDLE;
    }
    return 0;
}

int At3_Shutdown(void)
{
    int index = 0;
    do {
        if (g_At3Threads[index] > 0) {
            sceKernelWaitThreadEnd(g_At3Threads[index], 0);
        }
        if (g_At3StreamBuffers[index] != 0) {
            Heap_FreeOrFail(Heap_Get(HEAP_SOUND), g_At3StreamBuffers[index]);
            g_At3StreamBuffers[index] = 0;
        }
        if (g_At3OutputBuffers[index] != 0) {
            Heap_FreeOrFail(Heap_Get(HEAP_SOUND), g_At3OutputBuffers[index]);
            g_At3OutputBuffers[index] = 0;
        }
        index += 1;
    } while (index < SOUND_CHANNEL_COUNT);
    return 0;
}

int At3_IsValidChannel(int channel)
{
    if (channel >= 0 && channel < SOUND_CHANNEL_COUNT)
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
        Clamp<int>(volume, 0, FULL_VOLUME);
        g_At3Volumes[channel] = volume;
    }
}

int At3_GetState(int channel)
{
    return g_At3States[channel];
}

unsigned char At3_IsBlockDone(int channel)
{
    return g_At3BlockDone[channel];
}

void At3_UpdateDelay(int channel)
{
    if (g_At3Delays[channel] > 0)
        g_At3Delays[channel]--;
}
