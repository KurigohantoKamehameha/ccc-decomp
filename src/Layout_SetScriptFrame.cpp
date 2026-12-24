#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" int Layout_SetScriptFrame(Layout *layout, int bank)
{
    if (!layout->mob)
        return 0;
    if (!layout->mob->layout)
        return 0;
    Mob_SetFrame(layout->mob->layout, bank);
    return 1;
}
