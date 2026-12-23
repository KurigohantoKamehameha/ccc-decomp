#include "game/layout.h"

extern "C" char D_089B89B8[];
extern "C" int Progress_IsState(int, void*);
extern "C" int Layout_Draw(Layout *);
extern "C" void func_088970FC(int p0){ int r0 = Progress_IsState((p0 + 176), (&D_089B89B8)); if (r0 == 0) { return; } Layout_Draw((Layout *)(p0 + 80)); return; }
