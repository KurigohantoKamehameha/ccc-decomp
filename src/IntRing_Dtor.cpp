#include "game/funcs.h"
#include "game/int_ring.h"
extern "C" char D_08A2CA48[1];
extern "C" void IntRing_Clear(void *);
extern "C" void IntRing_Dtor(struct IntRing *t, int f){ if (t) { t->fC = (int)((void *)D_08A2CA48); IntRing_Clear(t); if (f & 1) Mem_Free(t); } }
