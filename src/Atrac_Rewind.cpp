typedef struct { unsigned char *writePos; unsigned int writableByte; unsigned int minWriteByte; unsigned int filePos; unsigned char *writePos2; unsigned int writableByte2; unsigned int minWriteByte2; unsigned int filePos2; } BufInfo;
typedef struct O { int f0; char p[0x30]; int f34; int f38; int f3C; } O;
extern "C" int sceAtracGetBufferInfoForResetting(int, int, BufInfo *);
extern "C" int sceAtracResetPlayPosition(int, int, unsigned int, unsigned int);
extern "C" int MemFile_Read(int, int, unsigned char *, unsigned int, unsigned int);
extern "C" int File_ReadAsync(int, int, unsigned char *, unsigned int, unsigned int, int);
extern "C" int Atrac_Rewind(O *o, int u, int id, int sample)
{
    int r = 0; int n = 0;
    if (sample) {
        BufInfo bi;
        sceAtracGetBufferInfoForResetting(id, sample, &bi);
        if (bi.minWriteByte) {
            if (o->f38) n = MemFile_Read(o->f38, o->f3C, bi.writePos, bi.filePos, bi.writableByte);
            else n = File_ReadAsync(o->f34, o->f0, bi.writePos, bi.filePos, bi.writableByte, 1);
            if (n < 0) return r;
        }
        r = sceAtracResetPlayPosition(id, sample, n, 0);
    }
    return r;
}
