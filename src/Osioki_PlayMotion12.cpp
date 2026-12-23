#include "game/layout.h"

extern "C" int D_08A29338;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_PlayMotion12(int p0){ Layout_ClearFlags((Layout *)(p0 + 656), D_08A29338); int r1 = Layout_PlayMotion((Layout *)(p0 + 656), 0xC, 0x1, 0); return r1; }
