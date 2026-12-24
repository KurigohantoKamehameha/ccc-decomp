#include "game/funcs.h"
#include "game/layout.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; Layout a; char b[4]; };
extern "C" char EventUI_vtable[1];
extern "C" void EventUIState_Dtor(void *, int);
extern "C" void EventUI_Dtor(struct T *t, int f){ if (t) { t->vt = EventUI_vtable; EventUIState_Dtor(t->b, 2); Layout_Delete((int)(&t->a), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
