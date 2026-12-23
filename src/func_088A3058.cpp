#include "game/layout.h"

extern "C" int D_08A29338;
extern "C" int func_088B8838(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" void func_088A3058(int p0){ int r0 = func_088B8838((Layout *)(p0 + 80), D_08A29338); if (r0 != 0) { return; } Layout_PlayMotion((Layout *)(p0 + 80), 0xD, 0x1, 0); return; }
