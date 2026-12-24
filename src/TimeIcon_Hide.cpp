#include "game/layout.h"
#include "game/time_icon.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_HasFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);

extern "C" void TimeIcon_Hide(TimeIcon *icon)
{
    int result = Layout_HasFlags((Layout *)((char *)&icon->layout), g_LayoutHidden);
    if (result != 0) {
        return;
    }
    Layout_PlayMotion((Layout *)((char *)&icon->layout), 0xD, 1, 0);
}
