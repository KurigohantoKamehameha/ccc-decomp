#include "game/funcs.h"
#include "game/layout.h"
#include "game/progress.h"
extern "C" char Progress_vtable[1];
extern "C" void ProgressState_Dtor(void *, int);
extern "C" void Progress_Dtor(struct Progress *t, int f){ if (t) { t->vtable = Progress_vtable; ProgressState_Dtor(((char *)&t->state), 2); Layout_Delete((int)(&t->layout), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
