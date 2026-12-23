#include "game/funcs.h"
#include "game/msg_dialog.h"
extern "C" char D_08A2D168[1];
extern "C" void MsgDialog_Dtor(struct MsgDialog *t, int f){ if (t) { t->vtable = D_08A2D168; if (f & 1) Mem_Free(t); } }
