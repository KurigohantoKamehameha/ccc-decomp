#include "game/funcs.h"
#include "game/char_table.h"

extern "C" {
typedef struct Pair {
    int a;
    int b;
} Pair;

void CharTable_Clear(CharTable *);
extern void *memset(void *, int, unsigned int);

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
}
