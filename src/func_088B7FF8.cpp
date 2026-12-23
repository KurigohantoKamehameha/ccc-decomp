#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29340;
extern "C" unsigned int D_08A29344;

extern "C" void func_088B7FF8(Layout *l)
{
    l->fade = 0.0f;
    l->fadeStep = 0.0f;
    Layout_ClearFlags(l, D_08A29344);
    Layout_ClearFlags(l, D_08A29340);
}
