#include "game/atrac.h"

extern "C" unsigned char D_08ADFB70[];
extern "C" unsigned char D_08ADFB72[];
extern "C" int D_08ADFB7C[];
extern "C" int D_08ADFB88[];
extern "C" int D_08A29A80[];
extern "C" char D_089BE864[];
extern "C" int At3_IsValidChannel(int);
extern "C" int ObjFile_FindDataByName(int, int, int *);
extern "C" int Atrac_Decode(unsigned int, void *);
extern "C" int sceKernelCreateThread(const char *, int (*)(unsigned int, void *), int, int, unsigned int, void *);
extern "C" int sceKernelStartThread(int, unsigned int, void *);
extern "C" int Sound_PlayAt3(Atrac *a)
{
    if (!At3_IsValidChannel(a->channel)) return -1;
    if (D_08ADFB70[a->channel] == 1 || D_08ADFB72[a->channel] == 1) return -1;
    if (!((int)a->name)) return -1;
    D_08ADFB70[a->channel] = 1;
    D_08ADFB72[a->channel] = 0;
    D_08ADFB7C[a->channel] = 0;
    a->memFile = ObjFile_FindDataByName(((int)a->name), 0, &a->memFileSize);
    D_08A29A80[a->channel] = sceKernelCreateThread(D_089BE864, Atrac_Decode, 0x10, 0x10000, 0, 0);
    if (D_08A29A80[a->channel] < 0) return -1;
    if (sceKernelStartThread(D_08A29A80[a->channel], 0x40, a)) {
        D_08ADFB70[a->channel] = 0;
        return -1;
    }
    D_08ADFB88[a->channel] = 1;
    return D_08A29A80[a->channel];
}
