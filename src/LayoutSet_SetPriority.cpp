#include "game/layout.h"

extern "C" {
extern void Layout_SetPriority(Layout *, int);

void LayoutSet_SetPriority(Layout *widgets, int priority)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_SetPriority(&widgets[i], priority);
}
}
