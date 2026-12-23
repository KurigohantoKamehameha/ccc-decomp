#include "game/layout_funcs.h"

extern "C" int func_088B705C(Layout *l, int part)
{
    if (part < 0)
        return 0;
    func_088B9D74(l, part, -1);
    return 1;
}
