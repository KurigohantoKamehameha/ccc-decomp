#include "game/layout.h"
#include "game/osioki.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);

extern "C" void Osioki_ShowOneChoice(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->selectLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->cursorLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->filterLayout), 0xB, 0, 0);
    Layout_PlayMotion((Layout *)((char *)&osioki->selectLayout), 2, 0, 0);
}
