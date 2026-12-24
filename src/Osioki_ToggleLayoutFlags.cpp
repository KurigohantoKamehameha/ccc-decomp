#include "game/layout.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"

extern "C" int Layout_SetFlags(Layout *, int, int);
extern "C" int Layout_ClearFlags(Layout *, int, int);

int Osioki_ToggleLayoutFlags(Osioki *osioki, int p1)
{
    if (!((p1 & 0xFF) == 0)) {
        int r1 = Layout_ClearFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden, g_LayoutHidden);
        return r1;
    }
    int r0 = Layout_SetFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden, g_LayoutHidden);
    return r0;
}
