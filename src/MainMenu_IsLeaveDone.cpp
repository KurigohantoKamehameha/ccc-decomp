#include "game/layout.h"

extern "C" int Layout_IsMotionStopAt(Layout *, int);
extern "C" int MainMenu_IsLeaveDone(int p0){ int r0 = Layout_IsMotionStopAt((Layout *)(p0 + 288), 0x1); return r0; }
