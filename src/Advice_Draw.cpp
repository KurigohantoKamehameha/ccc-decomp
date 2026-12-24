#include "game/layout.h"
#include "game/advice.h"

extern "C" char Advice_UpdateMotion_method[];
extern "C" int Advice_IsState(void *, void*);
extern "C" int Layout_Draw(Layout *);
extern "C" void Advice_Draw(Advice *p0){ int r0 = Advice_IsState(((char *)&p0->state), (&Advice_UpdateMotion_method)); if (r0 == 0) { return; } Layout_Draw((Layout *)((char *)&p0->layout)); return; }
