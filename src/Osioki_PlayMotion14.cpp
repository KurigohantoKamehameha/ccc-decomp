#include "game/layout.h"

extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_PlayMotion14(int p0){ int r0 = Layout_PlayMotion((Layout *)(p0 + 656), 0xE, 0x1, 0); return r0; }
