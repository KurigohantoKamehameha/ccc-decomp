#include "game/layout_funcs.h"

extern "C" void Layout_SetLayer(Layout *layout, int layer)
{
    Script *s = Layout_GetScript(layout);
    if (s)
        s->layer = layer;
}
