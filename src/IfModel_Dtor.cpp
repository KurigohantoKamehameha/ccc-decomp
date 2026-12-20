#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2C6D8[1];
extern "C" void *D_08A289C4;
extern "C" void IfModel_Unload(struct T *);
extern "C" void IfModel_Dtor(struct T *t, int f){ if (t) { t->vt = D_08A2C6D8; IfModel_Unload(t); D_08A289C4 = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
