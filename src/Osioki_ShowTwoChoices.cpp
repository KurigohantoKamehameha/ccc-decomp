#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"

void Osioki_ShowTwoChoices(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->selectLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->cursorLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->filterLayout), 0xB, 0, 0);
    Layout_PlayMotion((Layout *)((char *)&osioki->selectLayout), 3, 0, 0);
}
