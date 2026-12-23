#include "game/layout.h"

extern "C" int D_08A29338;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int func_08898710(int p0){ Layout_ClearFlags((Layout *)(p0 + 368), D_08A29338); Layout_ClearFlags((Layout *)(p0 + 176), D_08A29338); Layout_ClearFlags((Layout *)(p0 + 272), D_08A29338); Layout_PlayMotion((Layout *)(p0 + 368), 0xB, 0, 0); int r4 = Layout_PlayMotion((Layout *)(p0 + 176), 0x3, 0, 0); return r4; }
