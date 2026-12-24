#include "game/layout.h"
#include "game/time_icon.h"
#include "game/layout_funcs.h"
#include "game/time_icon_funcs.h"
#include "game/layout_globals.h"

void TimeIcon_Hide(TimeIcon *icon)
{
    int result = Layout_HasFlags((Layout *)((char *)&icon->layout), g_LayoutHidden);
    if (result != 0) {
        return;
    }
    Layout_PlayMotion((Layout *)((char *)&icon->layout), 0xD, 1, 0);
}
