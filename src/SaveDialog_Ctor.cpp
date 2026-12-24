#include "game/save_dialog.h"

extern "C" {
extern char D_08A1D050[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, char *, int);
void *memset(void *, int, unsigned int);

struct SaveDialog *SaveDialog_Ctor(struct SaveDialog *o)
{
    o->info = Heap_NewOrFail(Heap_Get(3), 0x67418, 2, 4, D_08A1D050, 0x9D);
    memset(o->info, 0, 0x67418);
    o->mode = -1;
    o->active = 0;
    o->done = 0;
    o->icon0Buffer = 0;
    o->icon0Size = 0;
    o->icon1Buffer = 0;
    o->icon1Size = 0;
    o->pictureBuffer = 0;
    o->pictureSize = 0;
    o->soundBuffer = 0;
    o->soundSize = 0;
    o->dataSize = 0;
    return o;
}
}
