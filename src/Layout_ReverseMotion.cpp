#include "game/layout_funcs.h"

extern "C" void Layout_ReverseMotion(Layout *l)
{
    l->mob->flags ^= 0x20;
    l->mob->flags &= ~2;
}
