#include "game/layout_funcs.h"

extern "C" unsigned int g_LayoutFadeActive;
extern "C" unsigned int g_LayoutFadingOut;

extern "C" void Layout_ClearFade(Layout *layout)
{
    layout->fade = 0.0f;
    layout->fadeStep = 0.0f;
    Layout_ClearFlags(layout, g_LayoutFadingOut);
    Layout_ClearFlags(layout, g_LayoutFadeActive);
}
