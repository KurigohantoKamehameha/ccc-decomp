#include "game/layout.h"
#include "game/osioki.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_SetFlags(Layout *, int, int);
extern "C" int Layout_ClearFlags(Layout *, int, int);
extern "C" int Osioki_ToggleLayoutFlags(Osioki *p0, int p1){ if (!((p1 & 0xFF) == 0)) { int r1 = Layout_ClearFlags((Layout *)((char *)&p0->filterLayout), g_LayoutHidden, g_LayoutHidden); return r1; } int r0 = Layout_SetFlags((Layout *)((char *)&p0->filterLayout), g_LayoutHidden, g_LayoutHidden); return r0; }
