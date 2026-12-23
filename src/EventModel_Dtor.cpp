#include "game/funcs.h"
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CFC0[1];
extern "C" void EventModel_ReleasePak(void *);
extern "C" void EventModel_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CFC0; EventModel_ReleasePak(t); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
