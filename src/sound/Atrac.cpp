#include "game/ref.h"
#include "game/addr.h"
#include "game/atrac.h"
#include "game/at3_globals.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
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
int sceAtracGetRemainFrame(int, int *);
int sceAtracDecodeData(int, void *, int *, int *, int *);
int sceAtracGetInternalErrorInfo(int, int *);
int sceAtracGetNextDecodePosition(int, int *);
int sceKernelExitDeleteThread(int);
int sceKernelDelayThread(int);
int func_08999EF8(int, int);
int func_08999F68(int, int, int, void *);
}

typedef struct BufInfo {
    REF(unsigned char) writePos;
    unsigned int writableByte;
    unsigned int minWriteByte;
    unsigned int filePos;
    REF(unsigned char) writePos2;
    unsigned int writableByte2;
    unsigned int minWriteByte2;
    unsigned int filePos2;
} BufInfo;

extern "C" {
extern int sceAtracGetBufferInfoForResetting(int, int, BufInfo *);
}

int Atrac_Rewind(Atrac *atrac, Addr u, int id, int sample)
{
    int result = 0;
    int readSize = 0;
    if (sample) {
        BufInfo bufInfo;
        sceAtracGetBufferInfoForResetting(id, sample, &bufInfo);
        if (bufInfo.minWriteByte) {
            if (atrac->file.data)
                readSize = MemFile_Read(
                    atrac->file.data, atrac->file.size, bufInfo.writePos, bufInfo.filePos, bufInfo.writableByte);
            else
                readSize = File_ReadAsync(
                    atrac->binder, atrac->name, (Addr)bufInfo.writePos, bufInfo.filePos, bufInfo.writableByte, 1);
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
    if (atrac->file.data) {
        readSize =
            MemFile_Read(atrac->file.data, atrac->file.size, (unsigned char *)atrac->heapBuffer, 0, atrac->bufferSize);
    } else {
        if (func_0897AA14(&atrac->binder))
            ok = 0;
        readSize = File_ReadAsync(atrac->binder, atrac->name, (Addr)atrac->heapBuffer, 0, atrac->bufferSize, 1);
    }
    atrac->atracId = -1;
    if (ok) {
        atrac->atracId = sceAtracSetDataAndGetID(atrac->heapBuffer, readSize);
        if (atrac->atracId < 0)
            ok = 0;
        else
            Atrac_Rewind(atrac, (Addr)&atrac->f10, atrac->atracId, atrac->startSamples[atrac->startIndex]);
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
    g_At3States[atrac->channel] = AT3_OPENED;
    return 0;
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

void Atrac_CloseFile(Atrac *atrac)
{
    if (!atrac->file.data) {
        R<Atrac> r(atrac);
        File_WaitClose(r.p->binder);
        func_0897AC98((void *)AS_POINTER(r.p->binder));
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
    g_At3States[atrac->channel] = AT3_IDLE;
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
    if (atrac->file.data) {
        MemFile_Read(atrac->file.data, atrac->file.size, buf, pos, size);
    } else {
        if (File_ReadAsync(atrac->binder, atrac->name, (Addr)buf, pos, size, 0) == -1)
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
    g_At3BlockDone[channel] = 0;
    if (Atrac_Open(atrac, 0x80) < 0) {
        g_At3Threads[channel] = 0;
        g_At3Stopping[channel] = 0;
        g_At3Playing[channel] = 0;
        g_At3States[channel] = AT3_IDLE;
        g_At3BlockDone[channel] = 0;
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
    outputBuf = (int *)(((Addr)g_At3OutputBuffers[channel] + 0x3C) & ~0x3F);
    writePos = 0;
    readPos = 0;
    volume = 0x8000;
    while (g_At3Delays[channel] > 0)
        sceKernelDelayThread(10000);
    g_At3States[channel] = AT3_DECODING;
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
            g_At3BlockDone[channel] = 0;
            func_08999EF8(channel, chunkSize);
            scaledVol = (int)(volume * gain);
            func_08999F68(channel, scaledVol, scaledVol, outputBuf + readPos);
            readPos += chunkSize;
        }
        g_At3BlockDone[channel] = on;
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
