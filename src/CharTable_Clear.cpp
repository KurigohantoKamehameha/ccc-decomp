#include "game/char_table.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
void CharTable_ClearRow(CharTable *, int);

void CharTable_Clear(CharTable *h)
{
    long long i;
    if (!h->entries)
        return;
    for (i = ((unsigned int)h->count) - 1; i >= 0; i--)
        CharTable_ClearRow(h, i);
    Mem_FreeHeap3(h->entries);
    h->entries = 0;
}
}
