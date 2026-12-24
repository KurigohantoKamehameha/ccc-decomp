#include "game/funcs.h"
#include "game/layout.h"
#include "game/mission.h"
extern "C" char Mission_vtable[1];
extern "C" void MissionState_Dtor(void *, int);
extern "C" void Mission_Dtor(struct Mission *t, int f){ if (t) { t->vtable = Mission_vtable; MissionState_Dtor(((char *)&t->state), 2); Layout_Delete((int)(&t->layout), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
