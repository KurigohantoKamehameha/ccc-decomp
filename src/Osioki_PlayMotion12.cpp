#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"

void Osioki_PlayMotion12(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->hpLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xC, 1, 0);
}
