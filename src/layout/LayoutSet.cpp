#include "game/array_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/mem_funcs.h"

Layout *LayoutSet_Ctor(Layout *set)
{
    __vec_new(set, 3, sizeof(Layout), Layout_Init);
    return set;
}

void LayoutSet_Dtor(Layout *set, int flags)
{
    if (!set)
        return;
    __vec_delete(set, 3, sizeof(Layout), Layout_Delete, 0, 0);
    if (!(flags & 1))
        return;
    Mem_Free(set);
}

void LayoutSet_Release(Layout *set)
{
    int i;
    for (i = 2; i >= 0; i--)
        Layout_Release(&set[i]);
}

void LayoutSet_SetPriority(Layout *set, int priority)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_SetPriority(&set[i], priority);
}
