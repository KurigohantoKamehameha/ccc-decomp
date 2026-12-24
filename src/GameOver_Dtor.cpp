#include "game/funcs.h"
struct T { char p0[0x44]; void *f44; };
extern "C" char GameOver_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void GameOver_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)GameOver_vtable; FileBuf_Release(((char *)t + 0x1A0)); FileBuf_Dtor(((char *)t + 0x1A0), 2); PopupDialog_Dtor(((char *)t + 0x70), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
