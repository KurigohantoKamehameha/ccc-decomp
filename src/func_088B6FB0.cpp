#include "game/layout_funcs.h"

extern "C" int func_088B6FB0(Layout *l, int part, int image, int index)
{
    if (part < 0)
        return 0;
    return func_088B9C38(l, part, image, index);
}
