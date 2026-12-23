#include "game/atrac.h"

extern "C" void *D_08A29A70[];
extern "C" int D_08ADFB88[];
extern "C" int MemFile_Read(int, int, void *, unsigned int, unsigned int);
extern "C" int func_0897AA14(int *);
extern "C" int File_ReadAsync(int, int, void *, int, unsigned int, int);
extern "C" int sceAtracSetDataAndGetID(void *, int);
extern "C" int sceAtracGetLoopStatus(int, int *, unsigned int *);
extern "C" int sceAtracSetLoopNum(int, int);
extern "C" int Atrac_Rewind(Atrac *, int *, int, int);
extern "C" void Atrac_Close(Atrac *);
extern "C" int Atrac_Open(Atrac *a)
{
    int ok, n;
    a->heapBuffer = D_08A29A70[a->channel];
    a->bufferSize = 0x20000;
    ok = 1;
    if (a->memFile) {
        n = MemFile_Read(a->memFile, a->memFileSize, a->heapBuffer, 0, a->bufferSize);
    } else {
        if (func_0897AA14(&a->binder)) ok = 0;
        n = File_ReadAsync(a->binder, a->name, a->heapBuffer, 0, a->bufferSize, 1);
    }
    a->atracId = -1;
    if (ok) {
        a->atracId = sceAtracSetDataAndGetID(a->heapBuffer, n);
        if (a->atracId < 0) ok = 0;
        else Atrac_Rewind(a, &a->f10, a->atracId, a->loopFiles[a->loopIndex]);
    }
    if (ok && a->f1C) {
        int st = 0;
        unsigned int lp = 0;
        sceAtracGetLoopStatus(a->atracId, &st, &lp);
        int num = 0; if (a->f1C == 1) num = -1; sceAtracSetLoopNum(a->atracId, num);
    }
    if (!ok) {
        Atrac_Close(a);
        return -1;
    }
    D_08ADFB88[a->channel] = 2;
    return 0;
}
