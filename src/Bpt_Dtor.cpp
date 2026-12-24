#include "game/funcs.h"
#include "game/bpt.h"
extern "C" char Bpt_vtable[1];
extern "C" void Bpt_Dtor(struct Bpt *t, int f){ if (t) { t->vtable = Bpt_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
