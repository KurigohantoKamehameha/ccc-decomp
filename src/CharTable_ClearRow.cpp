#include "game/funcs.h"
#include "game/protos.h"
#include "game/char_table.h"

extern "C" {
typedef struct Slot {
    void *p;
    int v;
} Slot;

void CharTable_ClearRow(CharTable *t, unsigned int i)
{
    if (((Slot *)t->entries) && i < t->count && ((Slot *)t->entries)[i].p) {
        Mem_FreeHeap3(((Slot *)t->entries)[i].p);
        ((Slot *)t->entries)[i].p = 0;
        ((Slot *)t->entries)[i].v = 0;
    }
}
}
