#include "game/layout.h"
#include "game/progress.h"

extern "C" char Progress_UpdateMain_method[];
extern "C" int Progress_IsState(void *, void*);
extern "C" int Layout_Draw(Layout *);
extern "C" void Progress_Draw(Progress *p0){ int r0 = Progress_IsState(((char *)&p0->state), (&Progress_UpdateMain_method)); if (r0 == 0) { return; } Layout_Draw((Layout *)((char *)&p0->layout)); return; }
