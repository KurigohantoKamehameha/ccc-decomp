#include "game/layout_funcs.h"

extern unsigned int g_LayoutHidden;

void Layout_Draw(Layout *l)
{
    if (Layout_HasFlags(l, g_LayoutHidden) != 1)
        LayoutMob_Draw(l->mob, l->pos.x, l->pos.y);
}
