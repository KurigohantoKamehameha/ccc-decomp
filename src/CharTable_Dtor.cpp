#include "game/funcs.h"
#include "game/char_table.h"
extern "C" char CharTable_vtable[1];
extern "C" void CharTable_Clear(void *);

extern "C" void CharTable_Dtor(CharTable *charTable, int f)
{
    if (charTable) {
        charTable->vtable = (void *)CharTable_vtable;
        CharTable_Clear(charTable);
        if (f & 1)
            Mem_Free(charTable);
    }
}
