#include "game/funcs.h"
#include "game/day_end.h"
extern "C" char D_08A2CC50[1];
extern "C" void DayEndState_Dtor(void *, int);
extern "C" void DayEnd_Dtor(struct DayEnd *t, int f){ if (t) { t->vtable = D_08A2CC50; DayEndState_Dtor(t->state, 2); Layout_Delete((int)(((char *)&t->layout)), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
