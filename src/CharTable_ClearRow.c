#include "game/funcs.h"
#include "game/protos.h"
typedef struct Slot { void *p; int v; } Slot;
typedef struct Tbl { Slot *s; unsigned int n; } Tbl;
void CharTable_ClearRow(Tbl *t, unsigned int i)
{
    if (t->s && i < t->n && t->s[i].p) {
        Mem_FreeHeap3(t->s[i].p);
        t->s[i].p = 0;
        t->s[i].v = 0;
    }
}
