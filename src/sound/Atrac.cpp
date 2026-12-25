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

int Atrac_Rewind(Atrac *atrac, int u, int id, int sample)
{
    int result = 0;
    int readSize = 0;
    if (sample) {
        BufInfo bufInfo;
        sceAtracGetBufferInfoForResetting(id, sample, &bufInfo);
        if (bufInfo.minWriteByte) {
            if (atrac->memFile)
                readSize = MemFile_Read(
                    atrac->memFile, atrac->memFileSize, bufInfo.writePos, bufInfo.filePos, bufInfo.writableByte);
            else
                readSize = File_ReadAsync(atrac->binder, (const char *)atrac->name, (int)bufInfo.writePos,
                    bufInfo.filePos, bufInfo.writableByte, 1);
            if (readSize < 0)
                return result;
        }
        result = sceAtracResetPlayPosition(id, sample, readSize, 0);
    }
    return result;
}

int Atrac_Open(Atrac *atrac, int arg1)
{
    int ok, readSize;
    atrac->heapBuffer = g_At3StreamBuffers[atrac->channel];
    atrac->bufferSize = 0x20000;
    ok = 1;
    if (atrac->memFile) {
        readSize =
            MemFile_Read(atrac->memFile, atrac->memFileSize, (unsigned char *)atrac->heapBuffer, 0, atrac->bufferSize);
    } else {
        if (func_0897AA14(&atrac->binder))
            ok = 0;
        readSize =
            File_ReadAsync(atrac->binder, (const char *)atrac->name, (int)atrac->heapBuffer, 0, atrac->bufferSize, 1);
    }
    atrac->atracId = -1;
    if (ok) {
        atrac->atracId = sceAtracSetDataAndGetID(atrac->heapBuffer, readSize);
        if (atrac->atracId < 0)
            ok = 0;
        else
            Atrac_Rewind(atrac, (int)&atrac->f10, atrac->atracId, atrac->loopFiles[atrac->loopIndex]);
    }
    if (ok && atrac->loop) {
        int st = 0;
        unsigned int lp = 0;
        sceAtracGetLoopStatus(atrac->atracId, &st, &lp);
        int loopNum = 0;
        if (atrac->loop == 1)
            loopNum = -1;
        sceAtracSetLoopNum(atrac->atracId, loopNum);
    }
    if (!ok) {
        Atrac_Close(atrac);
        return -1;
    }
    g_At3States[atrac->channel] = 2;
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

void Atrac_Close(Atrac *atrac)
{
    if (atrac->atracId >= 0) {
        sceAtracReleaseAtracID(atrac->atracId);
        atrac->atracId = -1;
    }
    if (atrac->f10 >= 0) {
        atrac->f10 = -1;
    }
    Atrac_CloseFile(atrac);
    g_At3Playing[atrac->channel] = 0;
    g_At3Stopping[atrac->channel] = 0;
    g_At3States[atrac->channel] = 0;
}

void Atrac_GetStreamInfo(Atrac *atrac)
{
    unsigned char *buf;
    unsigned int size, pos;
    int result;
    if (atrac->needsData) {
        Atrac_AddData(atrac);
        return;
    }
    result = sceAtracGetStreamDataInfo(atrac->atracId, &buf, &size, &pos);
    if (size == 0 || result < 0)
        return;
    if (atrac->memFile) {
        MemFile_Read(atrac->memFile, atrac->memFileSize, buf, pos, size);
    } else {
        if (File_ReadAsync(atrac->binder, (const char *)atrac->name, (int)buf, pos, size, 0) == -1)
            return;
        atrac->needsData = 1;
    }
}

void Atrac_AddData(Atrac *atrac)
{
    int readSize = File_GetReadSize(atrac->binder);
    if (readSize < 0)
        return;
    if (sceAtracAddStreamData(atrac->atracId, readSize) < 0)
        return;
    atrac->needsData = 0;
}
