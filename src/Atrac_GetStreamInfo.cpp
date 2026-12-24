#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_file_funcs.h"
extern "C" {
int sceAtracGetStreamDataInfo(int, unsigned char **, unsigned int *, unsigned int *);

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
}
