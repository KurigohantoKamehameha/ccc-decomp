#include "game/addr.h"
#include "game/ref.h"
#include "game/mem_funcs.h"
#include "game/table_funcs.h"

struct Arr {
    int a, b, c;
    unsigned short stride;
    unsigned short x;
    char data[1];
};

char *Table_GetRow(void *tableArg, int index)
{
    Arr *table = (Arr *)tableArg;
    char *base = table->data;
    return base + table->stride * index;
}

unsigned int Table_NewRowOrFail(int *table, unsigned int index, int count)
{
    int offset;
    void *row;
    if ((((*table) == 0) || (((unsigned int)table[1]) <= index)) ||
        ((row = Mem_NewArray(count << 2), row == (void *)0x0))) {
        return 0;
    }
    *((REF(void) *)AS_POINTER((*table) + (index * 8))) = row;
    offset = index * 8;
    *((int *)AS_POINTER(((*table) + offset) + 4)) = count;
    return 1;
}
