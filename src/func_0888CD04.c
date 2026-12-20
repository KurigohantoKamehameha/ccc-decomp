#include "game/layout.h"

extern void func_088B8848(Layout *, int);
void func_0888CD04(Layout *widgets, int v)
{
    int i;
    for (i = 0; i < 3; i++) func_088B8848(&widgets[i], v);
}
