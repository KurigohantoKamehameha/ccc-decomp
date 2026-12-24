#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char Reizyu_vtable[1];
extern "C" void ResTable_Remove(int);
extern "C" void Reizyu_Dtor(struct T *t, int f){ if (t) { t->vt = Reizyu_vtable; Layout_Release(t->a); TexBank_Free(0x13C); ResTable_Remove(0x417); LayoutRes_Unload(0x417); Layout_Delete((int)(t->a), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
