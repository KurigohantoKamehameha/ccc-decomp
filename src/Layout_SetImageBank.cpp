#include "game/layout_funcs.h"

extern "C" int Layout_SetImageBank(Layout *layout, int bank)
{
    return Layout_SetScriptFrame(layout, bank);
}
