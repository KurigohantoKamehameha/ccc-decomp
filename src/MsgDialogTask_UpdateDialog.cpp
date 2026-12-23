#include "game/funcs.h"
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
static inline unsigned char Ready(M* m){ return m->b0 && m->b1; }
extern "C" void MsgDialogTask_UpdateDialog(W* w){ if (w->b314 && Ready(&w->m48)) MsgDialog_Update(&w->m48); }
