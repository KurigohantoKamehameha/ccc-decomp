#include "game/funcs.h"
#include "game/trigger_get.h"
extern "C" char D_08A2CD70[1];
extern "C" void *D_08A29440;
extern "C" void TriggerGet_Dtor(struct TriggerGet *t, int f){ if (t) { t->vtable = D_08A2CD70; TriggerGet_ReleasePack(t); D_08A29440 = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
