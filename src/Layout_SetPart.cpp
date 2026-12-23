#include "game/layout_funcs.h"

extern "C" int Layout_SetPart(Layout *l, int part, int image)
{
    if (part < 0)
        return 0;
    return func_088B9BB0(l, part, image);
}
