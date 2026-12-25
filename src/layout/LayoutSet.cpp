#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern int __vec_delete(int, int, int, void *, int, int);
}

Layout *LayoutSet_Ctor(Layout *set)
{
    __vec_new(set, 3, sizeof(Layout), (void *)Layout_Init);
    return set;
}

void LayoutSet_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    __vec_delete(p0, 3, 0x60, (&Layout_Delete), 0, 0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)p0);
}

void LayoutSet_Release(Layout *set)
{
    int i;
    for (i = 2; i >= 0; i--)
        Layout_Release(&set[i]);
}

void LayoutSet_SetPriority(Layout *widgets, int priority)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_SetPriority(&widgets[i], priority);
}
