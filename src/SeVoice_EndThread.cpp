#include "game/se_voice_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_globals.h"

extern "C" {
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
}

int SeVoice_EndThread(void)
{
    int *p = ((int *)g_SeVoices);
    unsigned char *f = &g_SeVoiceThreadRunning;
    *f = 0;
    sceKernelWaitThreadEnd(*p, 0);
    sceKernelDeleteThread(*((int *)g_SeVoices));
    return 0;
}
