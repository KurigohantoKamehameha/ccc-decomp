#include "game/atrac.h"

extern "C" void *g_At3StreamBuffers[];
extern "C" int g_At3States[];
extern "C" int MemFile_Read(int, int, void *, unsigned int, unsigned int);
extern "C" int func_0897AA14(int *);
extern "C" int File_ReadAsync(int, int, void *, int, unsigned int, int);
extern "C" int sceAtracSetDataAndGetID(void *, int);
extern "C" int sceAtracGetLoopStatus(int, int *, unsigned int *);
extern "C" int sceAtracSetLoopNum(int, int);
extern "C" int Atrac_Rewind(Atrac *, int *, int, int);
extern "C" void Atrac_Close(Atrac *);

extern "C" int Atrac_Open(Atrac *a, int arg1)
{
    int ok, n;
    a->heapBuffer = g_At3StreamBuffers[a->channel];
    a->bufferSize = 0x20000;
    ok = 1;
    if (a->memFile) {
        n = MemFile_Read(a->memFile, a->memFileSize, a->heapBuffer, 0, a->bufferSize);
    } else {
        if (func_0897AA14(&a->binder))
            ok = 0;
        n = File_ReadAsync(a->binder, a->name, a->heapBuffer, 0, a->bufferSize, 1);
    }
    a->atracId = -1;
    if (ok) {
        a->atracId = sceAtracSetDataAndGetID(a->heapBuffer, n);
        if (a->atracId < 0)
            ok = 0;
        else
            Atrac_Rewind(a, &a->f10, a->atracId, a->loopFiles[a->loopIndex]);
    }
    if (ok && a->loop) {
        int st = 0;
        unsigned int lp = 0;
        sceAtracGetLoopStatus(a->atracId, &st, &lp);
        int num = 0;
        if (a->loop == 1)
            num = -1;
        sceAtracSetLoopNum(a->atracId, num);
    }
    if (!ok) {
        Atrac_Close(a);
        return -1;
    }
    g_At3States[a->channel] = 2;
    return 0;
}
