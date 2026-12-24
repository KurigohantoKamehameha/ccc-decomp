#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char Tutorial_vtable[1];
extern "C" void *g_Tutorial;
extern "C" void Tutorial_Unload(struct T *);
extern "C" void Tutorial_Dtor(struct T *t, int f){ if (t) { t->vt = Tutorial_vtable; Tutorial_Unload(t); g_Tutorial = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
