#include "game/funcs.h"
#include "game/protos.h"
typedef struct H { void *p; unsigned int n; } H;
void func_089A1F84(H *, int);
void func_089A1E98(H *h)
{
    long long i;
    if (!h->p) return;
    for (i = h->n - 1; i >= 0; i--) func_089A1F84(h, i);
    Mem_FreeHeap3(h->p);
    h->p = 0;
}
