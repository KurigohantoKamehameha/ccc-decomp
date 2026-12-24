#include "game/atrac.h"

extern "C" int File_GetReadSize(int);
extern "C" int sceAtracAddStreamData(int, unsigned int);

extern "C" void Atrac_AddData(Atrac *o)
{
    int n = File_GetReadSize(o->binder);
    if (n < 0)
        return;
    if (sceAtracAddStreamData(o->atracId, n) < 0)
        return;
    o->needsData = 0;
}
