#include "game/funcs.h"
#include "game/tutorial.h"
extern "C" char Tutorial_vtable[1];
extern "C" void *g_Tutorial;
extern "C" void Tutorial_Unload(struct Tutorial *);
extern "C" void Tutorial_Dtor(struct Tutorial *t, int f){ if (t) { t->vtable = Tutorial_vtable; Tutorial_Unload(t); g_Tutorial = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
