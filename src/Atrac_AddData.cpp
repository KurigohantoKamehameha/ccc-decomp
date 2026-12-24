#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"

extern "C" int sceAtracAddStreamData(int, unsigned int);

void Atrac_AddData(Atrac *o)
{
    int n = File_GetReadSize(o->binder);
    if (n < 0)
        return;
    if (sceAtracAddStreamData(o->atracId, n) < 0)
        return;
    o->needsData = 0;
}
