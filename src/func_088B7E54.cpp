#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29358;

extern "C" void func_088B7E54(Layout *l, int part)
{
    if (!func_088B8A24(l, part))
        return;
    func_088B75CC(l, part, D_08A29358);
}
