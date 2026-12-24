#include "game/funcs.h"
#include "game/trigger_get.h"
extern "C" char TriggerGet_vtable[1];
extern "C" void *g_TriggerGet;

extern "C" void TriggerGet_Dtor(struct TriggerGet *t, int f)
{
    if (t) {
        t->vtable = TriggerGet_vtable;
        TriggerGet_ReleasePack(t);
        g_TriggerGet = 0;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
