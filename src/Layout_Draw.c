#include "game/layout_funcs.h"

extern unsigned int D_08A29338;

void Layout_Draw(Layout *l)
{
    if (Layout_HasFlags(l, D_08A29338) != 1)
        LayoutMob_Draw(l->mob, l->pos.x, l->pos.y);
}
