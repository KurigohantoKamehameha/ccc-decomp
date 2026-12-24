#include "game/funcs.h"
#include "game/motion_set.h"
void *Heap3_NewTagged(int, int);
void *Heap3_NewArrayTagged(int, int);

MotionSet *MotionSet_New(int owner, int n, unsigned char pooled)
{
    MotionSet *a;
    int i;
    if (pooled) {
        a = Heap3_NewTagged(sizeof(MotionSet), 1);
        a->paks = Heap3_NewArrayTagged(n * 4, 1);
    } else {
        a = Mem_New(sizeof(MotionSet));
        a->paks = Mem_NewArray(n * 4);
    }
    a->model = owner;
    a->flags = 0;
    a->count = n;
    a->uvAnims = 0;
    for (i = 0; i < n; i++)
        a->paks[i] = 0;
    return a;
}
