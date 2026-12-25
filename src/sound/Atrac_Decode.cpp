#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char g_At3Playing[2], g_At3Stopping[2], g_At3Finished[2];
extern int g_At3Volumes[2], g_At3Positions[2], g_At3States[2], g_At3OutputBuffers[2], g_At3Threads[2], g_At3Delays[2];
int sceAtracGetRemainFrame(int, int *);
int sceAtracDecodeData(int, void *, int *, int *, int *);
int sceAtracGetInternalErrorInfo(int, int *);
int sceAtracGetNextDecodePosition(int, int *);
int sceKernelExitDeleteThread(int);
int sceKernelDelayThread(int);
void func_08999EF8(int, int);
void func_08999F68(int, int, int, void *);

static inline int Half(int n)
{
    return n / 2;
}

int Atrac_Decode(int size, Atrac *atrac)
{
    int channel = atrac->channel;
    int remain, half, writePos, readPos, volume, isEnd, decodedSamples, error;
    int *outputBuf;
    float gain;
    int on;
    g_At3Volumes[channel] = atrac->volume;
    g_At3Finished[channel] = 0;
    if (Atrac_Open(atrac, 0x80) < 0) {
        g_At3Threads[channel] = 0;
        g_At3Stopping[channel] = 0;
        g_At3Playing[channel] = 0;
        g_At3States[channel] = 0;
        g_At3Finished[channel] = 0;
        sceKernelExitDeleteThread(0);
        return -1;
    }
    {
        int *pr = &remain;
        *pr = 0;
        sceAtracGetRemainFrame(atrac->atracId, pr);
    }
    half = Half(remain);
    if (half < 1)
        half = 1;
    outputBuf = (int *)((g_At3OutputBuffers[channel] + 0x3C) & ~0x3F);
    writePos = 0;
    readPos = 0;
    volume = 0x8000;
    while (g_At3Delays[channel] > 0)
        sceKernelDelayThread(10000);
    g_At3States[channel] = 3;
    on = 1;
    do {
        int avail;
        if (sceAtracDecodeData(atrac->atracId, outputBuf + writePos, &decodedSamples, &isEnd, &remain) < 0)
            sceAtracGetInternalErrorInfo(atrac->atracId, &error);
        gain = g_At3Volumes[channel] * 256.0f * (1.0f / 32768.0f);
        writePos = (int)((unsigned int)writePos + decodedSamples);
        avail = writePos - readPos;
        if (avail >= 0x800) {
            int chunkSize = avail & ~0x3F, scaledVol;
            g_At3Finished[channel] = 0;
            func_08999EF8(channel, chunkSize);
            scaledVol = (int)(volume * gain);
            func_08999F68(channel, scaledVol, scaledVol, outputBuf + readPos);
            readPos += chunkSize;
        }
        g_At3Finished[channel] = on;
        if (writePos >= 0x1800) {
            writePos -= readPos;
            memcpy(outputBuf, outputBuf + readPos, writePos * 4);
            readPos = 0;
        }
        if (half >= remain && remain != -1 && remain != -2)
            Atrac_GetStreamInfo(atrac);
        if (g_At3Stopping[channel]) {
            volume = 0;
            isEnd = on;
        }
        sceKernelDelayThread(10000);
    } while (!isEnd);
    sceAtracGetNextDecodePosition(atrac->atracId, &g_At3Positions[channel]);
    if (volume && readPos < writePos) {
        int scaledVol, left = writePos - readPos;
        left = 0x800 - left;
        memset(outputBuf + writePos, 0, left * 4);
        func_08999EF8(atrac->channel, 0x800);
        scaledVol = (int)(volume * gain);
        func_08999F68(channel, scaledVol, scaledVol, outputBuf + readPos);
    }
    func_08999F68(channel, volume, volume, 0);
    Atrac_Close(atrac);
    g_At3Threads[channel] = 0;
    sceKernelExitDeleteThread(0);
    return 0;
}
#ifdef __cplusplus
}
#endif
