#include "game/funcs.h"
#include "game/protos.h"
typedef struct H { void *p; unsigned int n; } H;
void CharTable_ClearRow(H *, int);
void CharTable_Clear(H *h)
{
    long long i;
    if (!h->p) return;
    for (i = h->n - 1; i >= 0; i--) CharTable_ClearRow(h, i);
    Mem_FreeHeap3(h->p);
    h->p = 0;
}
