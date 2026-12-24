#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char ReizyuLeo_vtable[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void ResTable_Remove(int);
extern "C" void TexBank_Free(int);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void ReizyuLeo_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)ReizyuLeo_vtable; Layout_Release(((char *)t + 0x50)); TexBank_Free(0x146); ResTable_Remove(0x446); LayoutRes_Unload(0x447); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
