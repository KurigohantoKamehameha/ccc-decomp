#include "game/layout_funcs.h"

extern "C" int func_088B7160(Layout *l, int part, int *image)
{
    if (part < 0)
        return 0;
    return func_088B9CD0(l->mob, part, image);
}
