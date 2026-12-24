#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char TitleAdvice_vtable[1];
extern "C" void *g_TitleAdvice;
extern "C" void Advice_Unload(struct T *);
extern "C" void TitleAdvice_Dtor(struct T *t, int f){ if (t) { t->vt = TitleAdvice_vtable; Advice_Unload(t); g_TitleAdvice = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
