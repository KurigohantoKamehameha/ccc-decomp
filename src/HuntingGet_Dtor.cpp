#include "game/funcs.h"
#include "game/hunting_get.h"
extern "C" char D_08A2CD40[1];
extern "C" void *D_08A29438;
extern "C" void HuntingGet_Unload(struct HuntingGet *);
extern "C" void HuntingGet_Dtor(struct HuntingGet *t, int f){ if (t) { t->vtable = D_08A2CD40; HuntingGet_Unload(t); D_08A29438 = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
