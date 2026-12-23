#include "game/layout_funcs.h"

extern "C" unsigned int g_LayoutFadedOut;

extern "C" int Layout_IsFadedOut(Layout *l)
{
    return Layout_HasFlags(l, g_LayoutFadedOut);
}
