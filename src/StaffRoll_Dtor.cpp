#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CB18[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void StaffRollState_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void StaffRoll_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CB18; StaffRollState_Dtor(((char *)t + 0x110), 2); Layout_Delete(((char *)t + 0xB0), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
