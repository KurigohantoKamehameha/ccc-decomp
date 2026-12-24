#include "game/layout_funcs.h"
#include "game/layout_set_funcs.h"

extern "C" void *__vec_new(void *, int, int, void *);

Layout *LayoutSet_Ctor(Layout *set)
{
    __vec_new(set, 3, sizeof(Layout), (void *)Layout_Init);
    return set;
}
