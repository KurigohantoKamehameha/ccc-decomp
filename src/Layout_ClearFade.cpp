#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" void Layout_ClearFade(Layout *layout)
{
    layout->fade = 0.0f;
    layout->fadeStep = 0.0f;
    Layout_ClearFlags(layout, g_LayoutFadingOut);
    Layout_ClearFlags(layout, g_LayoutFadeActive);
}
