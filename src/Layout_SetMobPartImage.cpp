#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_SetMobPartImage(Layout *layout, int part, int image)
{
    if (!layout->mob)
        return;
    if (!layout->mob->layout)
        return;
    Mob_SetPartImage(layout->mob->layout, part, 0, image);
}
