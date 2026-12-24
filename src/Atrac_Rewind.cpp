#include "game/atrac.h"

typedef struct BufInfo
{
    unsigned char *writePos;
    unsigned int writableByte;
    unsigned int minWriteByte;
    unsigned int filePos;
    unsigned char *writePos2;
    unsigned int writableByte2;
    unsigned int minWriteByte2;
    unsigned int filePos2;
} BufInfo;

extern "C" int sceAtracGetBufferInfoForResetting(int, int, BufInfo *);
extern "C" int sceAtracResetPlayPosition(int, int, unsigned int, unsigned int);
extern "C" int MemFile_Read(int, int, unsigned char *, unsigned int, unsigned int);
extern "C" int File_ReadAsync(int, int, unsigned char *, unsigned int, unsigned int, int);

extern "C" int Atrac_Rewind(Atrac *o, int u, int id, int sample)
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
                n = File_ReadAsync(o->binder, o->name, bi.writePos, bi.filePos, bi.writableByte, 1);
            if (n < 0)
                return r;
        }
        r = sceAtracResetPlayPosition(id, sample, n, 0);
    }
    return r;
}
