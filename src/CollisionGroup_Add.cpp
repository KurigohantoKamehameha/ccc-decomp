#include "game/dlist.h"
#include "game/collision_group_funcs.h"
#include "game/d_list_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/vfpu_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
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

void *CollisionGroup_Add(int a, char *list, int c, void *mat)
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
        DList_InsertBefore((DListNode *)(list + 0x50), &t->node);
    }
    return t;
}
