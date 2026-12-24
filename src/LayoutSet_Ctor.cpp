#include "game/layout_funcs.h"

extern "C" void *__vec_new(void *, int, int, void *);

extern "C" Layout *LayoutSet_Ctor(Layout *set)
{
    __vec_new(set, 3, sizeof(Layout), (void *)Layout_Init);
    return set;
}
