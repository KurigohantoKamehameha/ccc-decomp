#include "game/layout_funcs.h"

extern "C" int Layout_SetScriptFrame(Layout *l, int bank)
{
    if (!l->mob)
        return 0;
    if (!l->mob->layout)
        return 0;
    Mob_SetFrame(l->mob->layout, bank);
    return 1;
}
