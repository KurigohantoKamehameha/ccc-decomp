#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; };
extern "C" char LoadScreen_vtable[1];
extern "C" void LoadScreen_Dtor(struct T *t, int f){ if (t) { t->vt = LoadScreen_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
