#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"

void Osioki_ToggleLayoutFlags(Osioki *osioki, bool show)
{
    if (show) {
        Layout_ClearFlags(&osioki->filterLayout, g_LayoutHidden);
        return;
    }
    Layout_SetFlags(&osioki->filterLayout, g_LayoutHidden);
}
