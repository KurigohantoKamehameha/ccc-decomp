#include "game/atrac.h"

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char g_At3Playing[2], g_At3Stopping[2], g_At3Finished[2];
extern int g_At3Volumes[2], g_At3Positions[2], g_At3States[2], g_At3OutputBuffers[2], g_At3Threads[2], g_At3Delays[2];
int Atrac_Open(Atrac *, int);
void Atrac_Close(Atrac *);
void Atrac_GetStreamInfo(Atrac *);
int sceAtracGetRemainFrame(int, int *);
int sceAtracDecodeData(int, void *, int *, int *, int *);
int sceAtracGetInternalErrorInfo(int, int *);
int sceAtracGetNextDecodePosition(int, int *);
int sceKernelExitDeleteThread(int);
int sceKernelDelayThread(int);
void func_08999EF8(int, int);
void func_08999F68(int, int, int, void *);
void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);

static inline int Half(int n)
{
    return n / 2;
}

int Atrac_Decode(int size, Atrac *s)
{
    int ch = s->channel;
    int remain, half, wr, rd, vol, end, n, err;
    int *buf;
    float gain;
    int on;
    g_At3Volumes[ch] = s->volume;
    g_At3Finished[ch] = 0;
    if (Atrac_Open(s, 0x80) < 0) {
        g_At3Threads[ch] = 0;
        g_At3Stopping[ch] = 0;
        g_At3Playing[ch] = 0;
        g_At3States[ch] = 0;
        g_At3Finished[ch] = 0;
        sceKernelExitDeleteThread(0);
        return -1;
    }
    {
        int *pr = &remain;
        *pr = 0;
        sceAtracGetRemainFrame(s->atracId, pr);
    }
    half = Half(remain);
    if (half < 1)
        half = 1;
    buf = (int *)((g_At3OutputBuffers[ch] + 0x3C) & ~0x3F);
    wr = 0;
    rd = 0;
    vol = 0x8000;
    while (g_At3Delays[ch] > 0)
        sceKernelDelayThread(10000);
    g_At3States[ch] = 3;
    on = 1;
    do {
        int avail;
        if (sceAtracDecodeData(s->atracId, buf + wr, &n, &end, &remain) < 0)
            sceAtracGetInternalErrorInfo(s->atracId, &err);
        gain = g_At3Volumes[ch] * 256.0f * (1.0f / 32768.0f);
        wr = (int)((unsigned int)wr + n);
        avail = wr - rd;
        if (avail >= 0x800) {
            int m = avail & ~0x3F, v;
            g_At3Finished[ch] = 0;
            func_08999EF8(ch, m);
            v = (int)(vol * gain);
            func_08999F68(ch, v, v, buf + rd);
            rd += m;
        }
        g_At3Finished[ch] = on;
        if (wr >= 0x1800) {
            wr -= rd;
            memcpy(buf, buf + rd, wr * 4);
            rd = 0;
        }
        if (half >= remain && remain != -1 && remain != -2)
            Atrac_GetStreamInfo(s);
        if (g_At3Stopping[ch]) {
            vol = 0;
            end = on;
        }
        sceKernelDelayThread(10000);
    } while (!end);
    sceAtracGetNextDecodePosition(s->atracId, &g_At3Positions[ch]);
    if (vol && rd < wr) {
        int v, left = wr - rd;
        left = 0x800 - left;
        memset(buf + wr, 0, left * 4);
        func_08999EF8(s->channel, 0x800);
        v = (int)(vol * gain);
        func_08999F68(ch, v, v, buf + rd);
    }
    func_08999F68(ch, vol, vol, 0);
    Atrac_Close(s);
    g_At3Threads[ch] = 0;
    sceKernelExitDeleteThread(0);
    return 0;
}
#ifdef __cplusplus
}
#endif
