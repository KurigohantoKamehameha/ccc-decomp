#include "game/res_table.h"
#include "game/res_table_funcs.h"

extern "C" ResTableEntry g_ResTable[256];

ResTableEntry *ResTable_Get(int id)
{
    ResTableEntry *e = g_ResTable;
    int i;
    for (i = 0; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return e;
}
