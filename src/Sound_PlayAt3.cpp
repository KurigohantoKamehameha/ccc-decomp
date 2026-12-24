#include "game/atrac.h"

extern "C" unsigned char g_At3Playing[];
extern "C" unsigned char g_At3Stopping[];
extern "C" int g_At3Positions[];
extern "C" int g_At3States[];
extern "C" int g_At3Threads[];
extern "C" char D_089BE864[];
extern "C" int At3_IsValidChannel(int);
extern "C" int ObjFile_FindDataByName(int, int, int *);
extern "C" int Atrac_Decode(unsigned int, void *);
extern "C" int sceKernelCreateThread(const char *, int (*)(unsigned int, void *), int, int, unsigned int, void *);
extern "C" int sceKernelStartThread(int, unsigned int, void *);

extern "C" int Sound_PlayAt3(Atrac *a)
{
    if (!At3_IsValidChannel(a->channel))
        return -1;
    if (g_At3Playing[a->channel] == 1 || g_At3Stopping[a->channel] == 1)
        return -1;
    if (!((int)a->name))
        return -1;
    g_At3Playing[a->channel] = 1;
    g_At3Stopping[a->channel] = 0;
    g_At3Positions[a->channel] = 0;
    a->memFile = ObjFile_FindDataByName(((int)a->name), 0, &a->memFileSize);
    g_At3Threads[a->channel] = sceKernelCreateThread(D_089BE864, Atrac_Decode, 0x10, 0x10000, 0, 0);
    if (g_At3Threads[a->channel] < 0)
        return -1;
    if (sceKernelStartThread(g_At3Threads[a->channel], 0x40, a)) {
        g_At3Playing[a->channel] = 0;
        return -1;
    }
    g_At3States[a->channel] = 1;
    return g_At3Threads[a->channel];
}
