#include "game/res_table.h"

extern "C" ResTableEntry g_ResTable[256];

extern "C" double *ResTable_GetItem(int id, int k)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (double *)e->resource + k;
}
