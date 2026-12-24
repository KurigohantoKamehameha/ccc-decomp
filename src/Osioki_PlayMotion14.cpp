#include "game/layout.h"
#include "game/osioki.h"

extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_PlayMotion14(Osioki *p0){ int r0 = Layout_PlayMotion((Layout *)((char *)&p0->hpLayout), 0xE, 0x1, 0); return r0; }
