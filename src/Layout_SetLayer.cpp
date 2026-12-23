#include "game/layout_funcs.h"

extern "C" void Layout_SetLayer(Layout *l, int layer)
{
    Script *s = Layout_GetScript(l);
    if (s)
        s->fD0 = layer;
}
