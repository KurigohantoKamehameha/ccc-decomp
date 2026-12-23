#include "game/layout_funcs.h"

extern "C" int func_088B8228(Layout *l)
{
    int layer = 0;
    Script *s = func_088B89AC(l);
    if (s)
        layer = s->fD0;
    return layer;
}
