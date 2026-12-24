#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_set_funcs.h"

extern "C" {
void LayoutSet_SetPriority(Layout *widgets, int priority)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_SetPriority(&widgets[i], priority);
}
}
