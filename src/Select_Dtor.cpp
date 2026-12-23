#include "game/funcs.h"
#include "game/select.h"
extern "C" char D_08A2CE60[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void Select_Dtor(struct Select *t, int f){ if (t) { t->vtable = D_08A2CE60; Layout_Dtor(t->f50, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
