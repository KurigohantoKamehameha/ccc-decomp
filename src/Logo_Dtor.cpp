#include "game/funcs.h"
#include "game/protos.h"
struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char Logo_vtable[1];
extern "C" void Logo_Dtor(struct T *t, int f){ if (t) { t->vt = Logo_vtable; Surface_Dtor(t->a, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
