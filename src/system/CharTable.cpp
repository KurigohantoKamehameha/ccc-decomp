#include "game/ref.h"
#include "game/addr.h"
#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/char_table_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *CharTable_Ctor(void *charTablePtr)
{
    CharTable *charTable = (CharTable *)charTablePtr;
    charTable->vtable = &CharTable_vtable;
    charTable->entries = 0;
    charTable->count = 0;
    return charTable;
}

void CharTable_Dtor(CharTable *charTable, int flag)
{
    if (charTable) {
        charTable->vtable = (void *)CharTable_vtable;
        CharTable_Clear(charTable);
        if (flag & 1)
            Mem_Free(charTable);
    }
}

int CharTable_Init(CharTable *charTable, unsigned int count)
{
    unsigned int i;
    CharTable_Clear(charTable);
    charTable->entries = (CharTableRow *)Mem_NewArray(count * 8);
    if (!charTable->entries)
        return 0;
    for (i = 0; i < count; i++) {
        memset(&charTable->entries[i], 0, 4);
        charTable->entries[i].count = 0;
    }
    charTable->count = count;
    return 1;
}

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

void CharTable_ClearRow(CharTable *charTable, unsigned int i)
{
    if (charTable->entries && i < charTable->count && charTable->entries[i].data) {
        Mem_FreeHeap3(charTable->entries[i].data);
        charTable->entries[i].data = 0;
        charTable->entries[i].count = 0;
    }
}

int CharTable_Set(Addr charTable, char **valueArg, int row, int col)
{
    int *value = (int *)valueArg;
    int *slot = (int *)CharTable_GetSlot((void *)charTable, row, col);
    if (!slot) {
        return 0;
    }
    *slot = *value;
    return 1;
}

int CharTable_Get(Addr charTable, char **outArg, int row, int col)
{
    int *out = (int *)outArg;
    int *slot = (int *)CharTable_FindSlot((void *)charTable, row, col);
    if (!slot) {
        return 0;
    }
    *out = *slot;
    return 1;
}

int CharTable_GetRowCount(CharTable *charTable)
{
    return charTable->count;
}

int CharTable_GetRowLength(void *charTable, unsigned int row)
{
    CharTableRow *entries = ((CharTable *)charTable)->entries;
    if (entries && row < (unsigned int)((CharTable *)charTable)->count) {
        return entries[row].count;
    }
    return 0;
}

Addr CharTable_GetSlot(void *charTable, unsigned int row, unsigned int col)
{
    CharTableRow *entries = ((CharTable *)charTable)->entries;
    if (entries && row < (unsigned int)((CharTable *)charTable)->count) {
        CharTableRow *slot = &entries[row];
        if (col < (unsigned int)slot->count) {
            return (Addr)((int *)slot->data + col);
        }
    }
    return 0;
}

Addr CharTable_FindSlot(void *charTable, unsigned int row, unsigned int col)
{
    CharTableRow *entries = ((CharTable *)charTable)->entries;
    if (entries && row < (unsigned int)((CharTable *)charTable)->count) {
        CharTableRow *slot = &entries[row];
        if (col < (unsigned int)slot->count) {
            return (Addr)((int *)slot->data + col);
        }
    }
    return 0;
}
