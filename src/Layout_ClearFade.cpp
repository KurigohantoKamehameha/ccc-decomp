#include "game/layout_funcs.h"

extern "C" unsigned int g_LayoutFadeActive;
extern "C" unsigned int g_LayoutFadingOut;

extern "C" void Layout_ClearFade(Layout *l)
{
    l->fade = 0.0f;
    l->fadeStep = 0.0f;
    Layout_ClearFlags(l, g_LayoutFadingOut);
    Layout_ClearFlags(l, g_LayoutFadeActive);
}
