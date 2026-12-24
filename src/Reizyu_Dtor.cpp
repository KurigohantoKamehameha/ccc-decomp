#include "game/funcs.h"
#include "game/reizyu.h"
extern "C" char Reizyu_vtable[1];
extern "C" void ResTable_Remove(int);
extern "C" void Reizyu_Dtor(struct Reizyu *t, int f){ if (t) { t->vtable = Reizyu_vtable; Layout_Release(((char *)&t->layout)); TexBank_Free(0x13C); ResTable_Remove(0x417); LayoutRes_Unload(0x417); Layout_Delete((int)(((char *)&t->layout)), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
