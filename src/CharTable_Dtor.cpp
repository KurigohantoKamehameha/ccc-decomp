#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/mem_funcs.h"
extern "C" char CharTable_vtable[1];

void CharTable_Dtor(CharTable *charTable, int f)
{
    if (charTable) {
        charTable->vtable = (void *)CharTable_vtable;
        CharTable_Clear(charTable);
        if (f & 1)
            Mem_Free(charTable);
    }
}
