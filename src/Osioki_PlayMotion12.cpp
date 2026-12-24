#include "game/layout.h"
#include "game/osioki.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);

extern "C" void Osioki_PlayMotion12(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->hpLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xC, 1, 0);
}
