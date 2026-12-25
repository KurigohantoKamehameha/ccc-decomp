#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/char_table_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *CharTable_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 8)) = (int *)&CharTable_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    return arg0;
}

void CharTable_Dtor(CharTable *charTable, int f)
{
    if (charTable) {
        charTable->vtable = (void *)CharTable_vtable;
        CharTable_Clear(charTable);
        if (f & 1)
            Mem_Free(charTable);
    }
}

typedef struct Pair {
    int a;
    int b;
} Pair;

int CharTable_Init(CharTable *charTable, unsigned int n)
{
    unsigned int i;
    CharTable_Clear(charTable);
    charTable->entries = Mem_NewArray(n * 8);
    if (((Pair *)charTable->entries) == 0)
        return 0;
    for (i = 0; i < n; i++) {
        memset(&((Pair *)charTable->entries)[i], 0, 4);
        ((Pair *)charTable->entries)[i].b = 0;
    }
    charTable->count = n;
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

int CharTable_Set(int p0, char **p1Arg, int p2, int p3)
{
    S1 *p1 = (S1 *)p1Arg;
    S2 *r0 = (S2 *)CharTable_GetSlot((void *)p0, p2, p3);
    if (r0 == 0) {
        return 0;
    }
    r0->value = p1->value;
    return 0x1;
}

int CharTable_Get(int p0, char **p1Arg, int p2, int p3)
{
    S2 *p1 = (S2 *)p1Arg;
    S1 *r0 = (S1 *)CharTable_FindSlot((void *)p0, p2, p3);
    if (r0 == 0) {
        return 0;
    }
    p1->value = r0->value;
    return 0x1;
}

int CharTable_GetRowCount(CharTable *charTable)
{
    return charTable->count;
}

int CharTable_GetRowLength(void *arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (*(int *)((char *)arg0 + 0));
    if ((temp_a2 != 0) && (arg1 < (unsigned int)(*(unsigned int *)((char *)arg0 + 4)))) {
        return (*(int *)((char *)((temp_a2 + (arg1 * 8))) + 4));
    }
    return 0;
}

int CharTable_GetSlot(void *arg0, unsigned int arg1, unsigned int arg2)
{
    int temp_a3_2;
    void *temp_a3;

    temp_a3_2 = (*(int *)((char *)arg0 + 0));
    if ((temp_a3_2 != 0) && (arg1 < (unsigned int)(*(unsigned int *)((char *)arg0 + 4)))) {
        temp_a3 = (void *)(temp_a3_2 + (arg1 * 8));
        if (arg2 < (unsigned int)(*(unsigned int *)((char *)temp_a3 + 4))) {
            return (*(int *)((char *)temp_a3 + 0)) + (arg2 * 4);
        }
    }
    return 0;
}

int CharTable_FindSlot(void *arg0, unsigned int arg1, unsigned int arg2)
{
    int temp_a3_2;
    void *temp_a3;

    temp_a3_2 = (*(int *)((char *)arg0 + 0));
    if ((temp_a3_2 != 0) && (arg1 < (unsigned int)(*(unsigned int *)((char *)arg0 + 4)))) {
        temp_a3 = (void *)(temp_a3_2 + (arg1 * 8));
        if (arg2 < (unsigned int)(*(unsigned int *)((char *)temp_a3 + 4))) {
            return (*(int *)((char *)temp_a3 + 0)) + (arg2 * 4);
        }
    }
    return 0;
}
