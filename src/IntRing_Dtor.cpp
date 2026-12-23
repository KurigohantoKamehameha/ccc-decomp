#include "game/funcs.h"
struct T { char p0[0xC]; void *fC; };
extern "C" char D_08A2CA48[1];
extern "C" void IntRing_Clear(void *);
extern "C" void IntRing_Dtor(struct T *t, int f){ if (t) { t->fC = (void *)D_08A2CA48; IntRing_Clear(t); if (f & 1) Mem_Free(t); } }
