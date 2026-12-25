#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/char_table_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *CharTable_Ctor(void *charTable)
{
    (*(int **)((char *)charTable + 8)) = (int *)&CharTable_vtable;
    (*(int *)((char *)charTable + 0)) = 0;
    (*(int *)((char *)charTable + 4)) = 0;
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

typedef struct Pair {
    int a;
    int b;
} Pair;

int CharTable_Init(CharTable *charTable, unsigned int count)
{
    unsigned int i;
    CharTable_Clear(charTable);
    charTable->entries = Mem_NewArray(count * 8);
    if (((Pair *)charTable->entries) == 0)
        return 0;
    for (i = 0; i < count; i++) {
        memset(&((Pair *)charTable->entries)[i], 0, 4);
        ((Pair *)charTable->entries)[i].b = 0;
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

typedef struct Slot {
    void *p;
    int v;
} Slot;

void CharTable_ClearRow(CharTable *charTable, unsigned int i)
{
    if (((Slot *)charTable->entries) && i < charTable->count && ((Slot *)charTable->entries)[i].p) {
        Mem_FreeHeap3(((Slot *)charTable->entries)[i].p);
        ((Slot *)charTable->entries)[i].p = 0;
        ((Slot *)charTable->entries)[i].v = 0;
    }
}

struct S1;
struct S2;

struct S1 {
    int value;
};

struct S2 {
    int value;
};

int CharTable_Set(int charTable, char **valueArg, int row, int col)
{
    S1 *value = (S1 *)valueArg;
    S2 *slot = (S2 *)CharTable_GetSlot((void *)charTable, row, col);
    if (slot == 0) {
        return 0;
    }
    slot->value = value->value;
    return 0x1;
}

int CharTable_Get(int charTable, char **outArg, int row, int col)
{
    S2 *out = (S2 *)outArg;
    S1 *slot = (S1 *)CharTable_FindSlot((void *)charTable, row, col);
    if (slot == 0) {
        return 0;
    }
    out->value = slot->value;
    return 0x1;
}

int CharTable_GetRowCount(CharTable *charTable)
{
    return charTable->count;
}

int CharTable_GetRowLength(void *charTable, unsigned int row)
{
    int entries;

    entries = (*(int *)((char *)charTable + 0));
    if ((entries != 0) && (row < (unsigned int)(*(unsigned int *)((char *)charTable + 4)))) {
        return (*(int *)((char *)((entries + (row * 8))) + 4));
    }
    return 0;
}

int CharTable_GetSlot(void *charTable, unsigned int row, unsigned int col)
{
    int entries;
    void *slot;

    entries = (*(int *)((char *)charTable + 0));
    if ((entries != 0) && (row < (unsigned int)(*(unsigned int *)((char *)charTable + 4)))) {
        slot = (void *)(entries + (row * 8));
        if (col < (unsigned int)(*(unsigned int *)((char *)slot + 4))) {
            return (*(int *)((char *)slot + 0)) + (col * 4);
        }
    }
    return 0;
}

int CharTable_FindSlot(void *charTable, unsigned int row, unsigned int col)
{
    int entries;
    void *slot;

    entries = (*(int *)((char *)charTable + 0));
    if ((entries != 0) && (row < (unsigned int)(*(unsigned int *)((char *)charTable + 4)))) {
        slot = (void *)(entries + (row * 8));
        if (col < (unsigned int)(*(unsigned int *)((char *)slot + 4))) {
            return (*(int *)((char *)slot + 0)) + (col * 4);
        }
    }
    return 0;
}
