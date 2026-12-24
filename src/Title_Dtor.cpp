#include "game/funcs.h"
struct T { char p0[0x44]; void *f44; };
extern "C" char Title_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Title_DeleteEffects(void *);
extern "C" void Title_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)Title_vtable; Title_DeleteEffects(t); FileBuf_Dtor(((char *)t + 0x68), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
