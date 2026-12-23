#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; };
extern "C" char D_08A2D3D0[1];
extern "C" void GameOverScene_Dtor(struct T *t, int f){ if (t) { t->vt = D_08A2D3D0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
