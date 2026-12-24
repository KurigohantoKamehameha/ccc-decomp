#include "game/layout.h"
#include "game/osioki.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_ShowTwoChoices(Osioki *p0){ Layout_ClearFlags((Layout *)((char *)&p0->filterLayout), g_LayoutHidden); Layout_ClearFlags((Layout *)((char *)&p0->selectLayout), g_LayoutHidden); Layout_ClearFlags((Layout *)((char *)&p0->cursorLayout), g_LayoutHidden); Layout_PlayMotion((Layout *)((char *)&p0->filterLayout), 0xB, 0, 0); int r4 = Layout_PlayMotion((Layout *)((char *)&p0->selectLayout), 0x3, 0, 0); return r4; }
