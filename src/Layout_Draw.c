#include "game/layout_funcs.h"

extern unsigned int D_08A29338;

void Layout_Draw(Layout *l)
{
    if (func_088B8838(l, D_08A29338) != 1)
        func_088B9D30(l->mob, l->pos.x, l->pos.y);
}
