#include "game/layout_funcs.h"

extern "C" int Layout_SetImageBank(Layout *l, int bank)
{
    return Layout_SetScriptFrame(l, bank);
}
