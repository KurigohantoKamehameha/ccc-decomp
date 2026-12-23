#include "game/layout_funcs.h"

extern "C" void func_088B81F8(Layout *l, int layer)
{
    Script *s = func_088B8990(l);
    if (s)
        s->fD0 = layer;
}
