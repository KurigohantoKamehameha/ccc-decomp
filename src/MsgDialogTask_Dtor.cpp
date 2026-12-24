#include "game/msg_dialog.h"
#include "game/funcs.h"

struct W { char pad[0x44]; void* vt; MsgDialog m48; char p2[0x2C8]; unsigned char b314; };
extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Dtor(MsgDialog*, int);
extern "C" void MsgDialogTask_Dtor(W* w, int flag){ if (w) { w->vt = MsgDialogTask_vtable; MsgDialog_Dtor(&w->m48, 2); List_Release(w, 0); if (flag & 1) Mem_Free(w); } }
