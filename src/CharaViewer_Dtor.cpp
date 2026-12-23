#include "game/funcs.h"
#include "game/chara_viewer.h"
extern "C" char D_08A2CEC0[1];
extern "C" void CharaViewer_Dtor(struct CharaViewer *t, int f){ if (t) { t->vtable = D_08A2CEC0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
