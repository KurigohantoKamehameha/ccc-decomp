#include "game/layout.h"

extern void Layout_SetPriority(Layout *, int);
void func_0888CD04(Layout *widgets, int v)
{
    int i;
    for (i = 0; i < 3; i++) Layout_SetPriority(&widgets[i], v);
}
