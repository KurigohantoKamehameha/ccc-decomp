#include "game/funcs.h"
#include "game/beginning.h"
extern "C" char D_08A2CDD0[1];
extern "C" void *D_08A294A8;
extern "C" void Beginning_Dtor(struct Beginning *t, int f){ if (t) { t->vtable = D_08A2CDD0; Beginning_ReleasePack(t); D_08A294A8 = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
