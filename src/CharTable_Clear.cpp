#include "game/char_table.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
void CharTable_ClearRow(CharTable *, int);

void CharTable_Clear(CharTable *charTable)
{
    long long i;
    if (!charTable->entries)
        return;
    for (i = ((unsigned int)charTable->count) - 1; i >= 0; i--)
        CharTable_ClearRow(charTable, i);
    Mem_FreeHeap3(charTable->entries);
    charTable->entries = 0;
}
}
