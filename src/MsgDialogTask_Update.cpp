#include "game/funcs.h"
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void MsgDialogTask_End(W*);
extern "C" void MsgDialogTask_Update(W* w){ if (w->b314) { MsgDialog_Finish(&w->m48); if (!w->m48.b0) MsgDialogTask_End(w); } }
