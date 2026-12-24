#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" int Layout_IsFadedOut(Layout *layout)
{
    return Layout_HasFlags(layout, g_LayoutFadedOut);
}
