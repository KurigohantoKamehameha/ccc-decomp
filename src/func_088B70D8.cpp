#include "game/layout_funcs.h"

extern "C" int func_088B70D8(Layout *l, int part, int image)
{
    if (part < 0)
        return 0;
    func_088B9D74(l, part, image);
    return 1;
}
