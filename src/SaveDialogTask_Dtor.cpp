#include "game/save_dialog.h"
#include "game/funcs.h"

struct W { char pad[0x44]; void* vt; SaveDialog m48; char p2[0x2C8]; unsigned char b314; };
extern "C" char SaveDialogTask_vtable[1];
extern "C" void SaveDialog_Dtor(SaveDialog*, int);
extern "C" void SaveDialogTask_Dtor(W* w, int flag){ if (w) { w->vt = SaveDialogTask_vtable; SaveDialog_Dtor(&w->m48, 2); List_Release(w, 0); if (flag & 1) Mem_Free(w); } }
