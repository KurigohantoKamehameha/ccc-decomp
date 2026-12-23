#include "game/layout.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_HasFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" void func_088A3058(int p0){ int r0 = Layout_HasFlags((Layout *)(p0 + 80), g_LayoutHidden); if (r0 != 0) { return; } Layout_PlayMotion((Layout *)(p0 + 80), 0xD, 0x1, 0); return; }
