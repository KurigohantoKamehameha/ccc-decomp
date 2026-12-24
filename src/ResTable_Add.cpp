#include "game/res_table.h"
#include "game/res_table_funcs.h"

extern "C" ResTableEntry g_ResTable[256];

void *ResTable_Add(const char *a, int id)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->resource == 0)
            break;
        if (e->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return (void *)ResTable_LoadFile(a, e, id);
}
