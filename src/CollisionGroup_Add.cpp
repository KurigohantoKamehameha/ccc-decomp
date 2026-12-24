#include "game/funcs.h"
#include "game/dlist.h"

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

struct T {
    int data;
    unsigned int flags;
    int f8;
    int useGrid;
    float matrix[16];
    DListNode node;
    char pad[0x60 - 0x5C];

    T() {}
};

extern "C" void DList_Init(DListNode *);
extern "C" void Vfpu_Mat4Identity(float *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void DList_InsertBefore(void *, DListNode *);

extern "C" void *CollisionGroup_Add(int a, char *list, int c, void *mat)
{
    T *t = new T;
    if (t) {
        DList_Init(&t->node);
        t->data = a;
        t->useGrid = c;
        t->flags = 2;
        if (mat) {
            memcpy(t->matrix, mat, 0x40);
            t->flags |= 1;
        } else
            Vfpu_Mat4Identity(t->matrix);
        t->node.data = t;
        DList_InsertBefore(list + 0x50, &t->node);
    }
    return t;
}
