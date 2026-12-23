#include "game/funcs.h"
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Dtor(M*, int);
extern "C" void MsgDialogTask_Dtor(W* w, int flag){ if (w) { w->vt = MsgDialogTask_vtable; MsgDialog_Dtor(&w->m48, 2); List_Release(w, 0); if (flag & 1) Mem_Free(w); } }
