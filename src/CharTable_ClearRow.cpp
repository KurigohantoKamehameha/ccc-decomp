#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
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
}
