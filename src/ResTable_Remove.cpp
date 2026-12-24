#include "game/res_table.h"

extern "C" ResTableEntry g_ResTable[256];
extern "C" void ResTable_FreeSlot(int);

extern "C" void ResTable_Remove(int id)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i != 256)
        ResTable_FreeSlot(i);
}
