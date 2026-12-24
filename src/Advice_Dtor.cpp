#include "game/funcs.h"
#include "game/layout.h"
#include "game/advice.h"
extern "C" char Advice_vtable[1];
extern "C" void AdviceState_Dtor(void *, int);
extern "C" void Advice_Dtor(struct Advice *t, int f){ if (t) { t->vtable = Advice_vtable; AdviceState_Dtor(((char *)&t->state), 2); Layout_Delete((int)(&t->layout), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
