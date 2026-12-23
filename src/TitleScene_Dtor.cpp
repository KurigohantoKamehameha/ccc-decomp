#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; };
extern "C" char TitleScene_vtable[1];
extern "C" void TitleScene_Dtor(struct T *t, int f){ if (t) { t->vt = TitleScene_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
