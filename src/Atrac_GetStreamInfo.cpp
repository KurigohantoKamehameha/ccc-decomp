#include "game/funcs.h"
#include "game/atrac.h"
extern "C" {

int sceAtracGetStreamDataInfo(int, unsigned char **, unsigned int *, unsigned int *);
int MemFile_Read(int, int, unsigned char *, unsigned int, unsigned int);
int File_ReadAsync(int, int, unsigned char *, unsigned int, unsigned int, int);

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
        if (File_ReadAsync(o->binder, o->name, buf, pos, size, 0) == -1)
            return;
        o->needsData = 1;
    }
}
}
