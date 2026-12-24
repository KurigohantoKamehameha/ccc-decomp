#include "game/funcs.h"
typedef struct Arr { int flags; int count; int *paks; int uvAnims; int model; } Arr;
void *Heap3_NewTagged(int, int);
void *Heap3_NewArrayTagged(int, int);
Arr *MotionSet_New(int owner, int n, unsigned char pooled)
{
    Arr *a;
    int i;
    if (pooled) {
        a = Heap3_NewTagged(sizeof(Arr), 1);
        a->paks = Heap3_NewArrayTagged(n * 4, 1);
    } else {
        a = Mem_New(sizeof(Arr));
        a->paks = Mem_NewArray(n * 4);
    }
    a->model = owner;
    a->flags = 0;
    a->count = n;
    a->uvAnims = 0;
    for (i = 0; i < n; i++) a->paks[i] = 0;
    return a;
}
