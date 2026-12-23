#include "game/layout_funcs.h"

extern "C" void Layout_SetMobPartImage(Layout *l, int part, int image)
{
    if (!l->mob)
        return;
    if (!l->mob->layout)
        return;
    Mob_SetPartImage(l->mob->layout, part, 0, image);
}
