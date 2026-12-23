#include "game/funcs.h"
#include "game/event_model.h"
extern "C" char D_08A2CFC0[1];
extern "C" void EventModel_ReleasePak(void *);
extern "C" void EventModel_Dtor(struct EventModel *t, int f){ if (t) { t->vtable = (void *)D_08A2CFC0; EventModel_ReleasePak(t); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
