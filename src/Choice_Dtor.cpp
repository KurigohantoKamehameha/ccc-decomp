#include "game/funcs.h"
#include "game/choice.h"
extern "C" char D_08A2CE90[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void Choice_Dtor(struct Choice *t, int f){ if (t) { t->vtable = D_08A2CE90; Layout_Dtor(t->surface, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
