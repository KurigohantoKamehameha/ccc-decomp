#include "game/layout_funcs.h"

extern "C" void Layout_ReverseMotion(Layout *layout)
{
    layout->mob->flags ^= 0x20;
    layout->mob->flags &= ~2;
}
