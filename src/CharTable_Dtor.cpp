#include "game/funcs.h"
#include "game/char_table.h"
extern "C" char CharTable_vtable[1];
extern "C" void CharTable_Clear(void *);

extern "C" void CharTable_Dtor(struct CharTable *t, int f)
{
    if (t) {
        t->vtable = (void *)CharTable_vtable;
        CharTable_Clear(t);
        if (f & 1)
            Mem_Free(t);
    }
}
