#include "game/layout.h"

extern void Layout_Draw(void *);
void func_0888CCBC(Layout *widgets)
{
    int i;
    for (i = 0; i < 3; i++) Layout_Draw(&widgets[i]);
}
