#include "game/layout.h"
#include "game/osioki.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_PlayMotion12(Osioki *p0){ Layout_ClearFlags((Layout *)((char *)&p0->hpLayout), g_LayoutHidden); int r1 = Layout_PlayMotion((Layout *)((char *)&p0->hpLayout), 0xC, 0x1, 0); return r1; }
