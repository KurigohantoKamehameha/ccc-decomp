#include "game/funcs.h"
#include "game/protos.h"
struct T { char pad[0x44]; void *vt; char p[0x40 - 0x38]; char a[0x50]; char b[4]; };
extern "C" char DeadEnd_vtable[1];
extern "C" void DeadEndState_Dtor(void *, int);
extern "C" void DeadEnd_Dtor(struct T *t, int f){ if (t) { t->vt = DeadEnd_vtable; DeadEndState_Dtor(t->b, 2); Surface_Dtor(t->a, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
