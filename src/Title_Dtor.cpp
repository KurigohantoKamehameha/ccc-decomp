#include "game/funcs.h"
#include "game/title_screen.h"
extern "C" char Title_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Title_DeleteEffects(void *);
extern "C" void Title_Dtor(struct Title *t, int f){ if (t) { t->vtable = (void *)Title_vtable; Title_DeleteEffects(t); FileBuf_Dtor(((char *)t + 0x68), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
