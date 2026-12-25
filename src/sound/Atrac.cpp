#include "game/atrac.h"
#include "game/at3_globals.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_file_funcs.h"

extern "C" {
extern int sceAtracResetPlayPosition(int, int, unsigned int, unsigned int);
extern int func_0897AA14(int *);
extern int sceAtracSetDataAndGetID(void *, int);
extern int sceAtracGetLoopStatus(int, int *, unsigned int *);
extern int sceAtracSetLoopNum(int, int);
extern void func_0897AC98(void *);
int sceAtracReleaseAtracID(int);
int sceAtracGetStreamDataInfo(int, unsigned char **, unsigned int *, unsigned int *);
extern int sceAtracAddStreamData(int, unsigned int);
}

typedef struct BufInfo {
    unsigned char *writePos;
    unsigned int writableByte;
    unsigned int minWriteByte;
    unsigned int filePos;
    unsigned char *writePos2;
    unsigned int writableByte2;
    unsigned int minWriteByte2;
    unsigned int filePos2;
} BufInfo;

extern "C" {
extern int sceAtracGetBufferInfoForResetting(int, int, BufInfo *);
}

int Atrac_Rewind(Atrac *o, int u, int id, int sample)
{
    int r = 0;
    int n = 0;
    if (sample) {
        BufInfo bi;
        sceAtracGetBufferInfoForResetting(id, sample, &bi);
        if (bi.minWriteByte) {
            if (o->memFile)
                n = MemFile_Read(o->memFile, o->memFileSize, bi.writePos, bi.filePos, bi.writableByte);
            else
                n = File_ReadAsync(o->binder, (const char *)o->name, (int)bi.writePos, bi.filePos, bi.writableByte, 1);
            if (n < 0)
                return r;
        }
        r = sceAtracResetPlayPosition(id, sample, n, 0);
    }
    return r;
}

int Atrac_Open(Atrac *a, int arg1)
{
    int ok, n;
    a->heapBuffer = g_At3StreamBuffers[a->channel];
    a->bufferSize = 0x20000;
    ok = 1;
    if (a->memFile) {
        n = MemFile_Read(a->memFile, a->memFileSize, (unsigned char *)a->heapBuffer, 0, a->bufferSize);
    } else {
        if (func_0897AA14(&a->binder))
            ok = 0;
        n = File_ReadAsync(a->binder, (const char *)a->name, (int)a->heapBuffer, 0, a->bufferSize, 1);
    }
    a->atracId = -1;
    if (ok) {
        a->atracId = sceAtracSetDataAndGetID(a->heapBuffer, n);
        if (a->atracId < 0)
            ok = 0;
        else
            Atrac_Rewind(a, (int)&a->f10, a->atracId, a->loopFiles[a->loopIndex]);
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

struct S {
    char pad[0x34];
    void *binder;
    int memFile;
};

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

void Atrac_CloseFile(Atrac *atrac)
{
    S *s = (S *)atrac;
    if (!s->memFile) {
        R<S> r(s);
        File_WaitClose((int)r.p->binder);
        func_0897AC98(r.p->binder);
    }
}

void Atrac_Close(Atrac *a)
{
    if (a->atracId >= 0) {
        sceAtracReleaseAtracID(a->atracId);
        a->atracId = -1;
    }
    if (a->f10 >= 0) {
        a->f10 = -1;
    }
    Atrac_CloseFile(a);
    g_At3Playing[a->channel] = 0;
    g_At3Stopping[a->channel] = 0;
    g_At3States[a->channel] = 0;
}

void Atrac_GetStreamInfo(Atrac *o)
{
    unsigned char *buf;
    unsigned int size, pos;
    int r;
    if (o->needsData) {
        Atrac_AddData(o);
        return;
    }
    r = sceAtracGetStreamDataInfo(o->atracId, &buf, &size, &pos);
    if (size == 0 || r < 0)
        return;
    if (o->memFile) {
        MemFile_Read(o->memFile, o->memFileSize, buf, pos, size);
    } else {
        if (File_ReadAsync(o->binder, (const char *)o->name, (int)buf, pos, size, 0) == -1)
            return;
        o->needsData = 1;
    }
}

void Atrac_AddData(Atrac *o)
{
    int n = File_GetReadSize(o->binder);
    if (n < 0)
        return;
    if (sceAtracAddStreamData(o->atracId, n) < 0)
        return;
    o->needsData = 0;
}
