#include "game/funcs.h"
#include "game/motion_set.h"
struct Model;

extern "C" {
void *Heap3_NewTagged(int, int);
void *Heap3_NewArrayTagged(int, int);

MotionSet *MotionSet_New(Model *owner, int n, unsigned char pooled)
{
    MotionSet *a;
    int i;
    if (pooled) {
        a = (MotionSet *)Heap3_NewTagged(sizeof(MotionSet), 1);
        a->paks = (void **)Heap3_NewArrayTagged(n * 4, 1);
    } else {
        a = (MotionSet *)Mem_New(sizeof(MotionSet));
        a->paks = (void **)Mem_NewArray(n * 4);
    }
    a->model = (void *)owner;
    a->flags = 0;
    a->count = n;
    a->uvAnims = 0;
    for (i = 0; i < n; i++)
        a->paks[i] = 0;
    return a;
}
}
