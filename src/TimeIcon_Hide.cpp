#include "game/layout.h"
#include "game/time_icon.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_HasFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" void TimeIcon_Hide(TimeIcon *p0){ int r0 = Layout_HasFlags((Layout *)((char *)&p0->layout), g_LayoutHidden); if (r0 != 0) { return; } Layout_PlayMotion((Layout *)((char *)&p0->layout), 0xD, 0x1, 0); return; }
