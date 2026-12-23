#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; };
extern "C" char LoadWait_vtable[1];
extern "C" void LoadWait_Dtor(struct T *t, int f){ if (t) { t->vt = LoadWait_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
