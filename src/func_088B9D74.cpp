#include "game/layout_funcs.h"

extern "C" void func_088B9D74(Layout *l, int part, int image)
{
    if (!l->mob)
        return;
    if (!l->mob->layout)
        return;
    Mob_SetPartImage(l->mob->layout, part, 0, image);
}
