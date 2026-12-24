#include "game/layout.h"
#include "game/main_menu.h"

extern "C" int Layout_IsMotionStopAt(Layout *, int);
extern "C" int MainMenu_IsLeaveDone(MainMenu *p0){ int r0 = Layout_IsMotionStopAt((Layout *)((char *)&p0->mainLayout), 0x1); return r0; }
