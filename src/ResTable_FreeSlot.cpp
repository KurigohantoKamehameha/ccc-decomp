#include "game/res_table.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/res_table_globals.h"

extern "C" {

void ResTable_FreeSlot(int i)
{
    ResTableEntry *e = &g_ResTable[i];
    if (e->resource) {
        Mem_FreeHeap3(e->resource);
        if (e->data) {
            ResTableEntry *f = e;
            File_Free(f->data);
        }
        e->resource = 0;
        e->id = -1;
        e->count = 0;
    }
}
}
