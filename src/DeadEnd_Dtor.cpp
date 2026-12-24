#include "game/funcs.h"
#include "game/protos.h"
#include "game/dead_end.h"
extern "C" char DeadEnd_vtable[1];
extern "C" void DeadEndState_Dtor(void *, int);
extern "C" void DeadEnd_Dtor(struct DeadEnd *t, int f){ if (t) { t->vtable = DeadEnd_vtable; DeadEndState_Dtor(((char *)&t->state), 2); Surface_Dtor(((char *)&t->image), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
