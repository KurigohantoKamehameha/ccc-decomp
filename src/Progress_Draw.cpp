#include "game/layout.h"

extern "C" char Progress_UpdateMain_method[];
extern "C" int Progress_IsState(int, void*);
extern "C" int Layout_Draw(Layout *);
extern "C" void Progress_Draw(int p0){ int r0 = Progress_IsState((p0 + 176), (&Progress_UpdateMain_method)); if (r0 == 0) { return; } Layout_Draw((Layout *)(p0 + 80)); return; }
