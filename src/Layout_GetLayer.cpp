#include "game/layout_funcs.h"

extern "C" int Layout_GetLayer(Layout *l)
{
    int layer = 0;
    Script *s = Layout_GetScriptConst(l);
    if (s)
        layer = s->fD0;
    return layer;
}
