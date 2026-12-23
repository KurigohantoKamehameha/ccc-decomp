#include "game/layout.h"

extern "C" int func_088B887C(Layout *);
extern "C" int Layout_Draw(Layout *);
extern "C" int func_088B88A4(Layout *);
extern "C" int func_088AF7A8(int p0){ func_088B887C((Layout *)(p0 + 80)); Layout_Draw((Layout *)(p0 + 80)); func_088B88A4((Layout *)(p0 + 80)); int r3 = Layout_Draw((Layout *)(p0 + 176)); return r3; }
