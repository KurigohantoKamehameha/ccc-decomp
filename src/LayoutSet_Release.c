#include "game/layout_funcs.h"

void LayoutSet_Release(Layout *set)
{
    int i;
    for (i = 2; i >= 0; i--)
        Layout_Release(&set[i]);
}
