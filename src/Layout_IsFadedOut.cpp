#include "game/layout_funcs.h"

extern "C" unsigned int g_LayoutFadedOut;

extern "C" int Layout_IsFadedOut(Layout *layout)
{
    return Layout_HasFlags(layout, g_LayoutFadedOut);
}
