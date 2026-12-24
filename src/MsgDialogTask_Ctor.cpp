#include "game/funcs.h"
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Ctor(M*);
extern "C" W* MsgDialogTask_Ctor(W* w){ Task_Ctor(w, 0); w->vt = MsgDialogTask_vtable; MsgDialog_Ctor(&w->m48); w->b314 = 0; return w; }
