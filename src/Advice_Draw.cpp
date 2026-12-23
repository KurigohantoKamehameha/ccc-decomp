#include "game/layout.h"

extern "C" char D_089B2BC0[];
extern "C" int Advice_IsState(int, void*);
extern "C" int Layout_Draw(Layout *);
extern "C" void Advice_Draw(int p0){ int r0 = Advice_IsState((p0 + 176), (&D_089B2BC0)); if (r0 == 0) { return; } Layout_Draw((Layout *)(p0 + 80)); return; }
