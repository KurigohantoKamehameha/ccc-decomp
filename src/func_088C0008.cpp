#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2CC50[1];
extern "C" void DayEndState_Dtor(void *, int);
extern "C" void func_088C0008(struct T *t, int f){ if (t) { t->vt = D_08A2CC50; DayEndState_Dtor(t->b, 2); Layout_Delete((int)(t->a), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
