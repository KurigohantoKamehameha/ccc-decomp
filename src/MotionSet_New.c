#include "game/funcs.h"
typedef struct Arr { int used; int size; int *data; int fC; int owner; } Arr;
void *Heap3_NewTagged(int, int);
void *Heap3_NewArrayTagged(int, int);
Arr *MotionSet_New(int owner, int n, unsigned char pooled)
{
    Arr *a;
    int i;
    if (pooled) {
        a = Heap3_NewTagged(sizeof(Arr), 1);
        a->data = Heap3_NewArrayTagged(n * 4, 1);
    } else {
        a = Mem_New(sizeof(Arr));
        a->data = Mem_NewArray(n * 4);
    }
    a->owner = owner;
    a->used = 0;
    a->size = n;
    a->fC = 0;
    for (i = 0; i < n; i++) a->data[i] = 0;
    return a;
}
