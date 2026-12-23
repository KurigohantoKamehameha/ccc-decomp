#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; };
extern "C" char D_08A2CEC0[1];
extern "C" void CharaViewer_Dtor(struct T *t, int f){ if (t) { t->vt = D_08A2CEC0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
