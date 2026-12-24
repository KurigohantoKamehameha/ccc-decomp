#include "game/se_voice_funcs.h"

extern "C" {
extern int *g_SeVoices;
extern unsigned char g_SeVoiceThreadRunning;
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
}

int SeVoice_EndThread(void)
{
    int *p = g_SeVoices;
    unsigned char *f = &g_SeVoiceThreadRunning;
    *f = 0;
    sceKernelWaitThreadEnd(*p, 0);
    sceKernelDeleteThread(*g_SeVoices);
    return 0;
}
