#include "game/layout_funcs.h"

extern "C" int Layout_GetLayer(Layout *layout)
{
    int layer = 0;
    Script *s = Layout_GetScriptConst(layout);
    if (s)
        layer = s->layer;
    return layer;
}
