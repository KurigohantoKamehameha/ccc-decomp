#include "game/funcs.h"
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2CD70[1];
extern "C" void *D_08A29440;
extern "C" void TriggerGet_Dtor(struct T *t, int f){ if (t) { t->vt = D_08A2CD70; TriggerGet_ReleasePack(t); D_08A29440 = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
