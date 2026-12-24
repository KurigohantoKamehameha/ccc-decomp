#include "game/install.h"
#include "game/funcs.h"

struct W { char pad[0x44]; void* vt; Install m48; char p2[0x2C8]; unsigned char b314; };
extern "C" char InstallTask_vtable[];
extern "C" void Install_Dtor(Install*, int);
extern "C" void InstallTask_Dtor(W* w, int flag){ if (w) { w->vt = InstallTask_vtable; Install_Dtor(&w->m48, 2); List_Release(w, 0); if (flag & 1) Mem_Free(w); } }
