#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"

extern "C" {
extern unsigned int g_LayoutHidden;

void Layout_Draw(Layout *layout)
{
    if (Layout_HasFlags(layout, g_LayoutHidden) != 1)
        LayoutMob_Draw(layout->mob, layout->pos.x, layout->pos.y);
}
}
