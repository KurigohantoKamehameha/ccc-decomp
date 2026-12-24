#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"

extern "C" int g_LayoutHidden;

void Osioki_PlayMotion12(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->hpLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xC, 1, 0);
}
