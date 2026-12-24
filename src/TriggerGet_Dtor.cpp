#include "game/trigger_get.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/trigger_get_globals.h"
extern "C" char TriggerGet_vtable[1];

void TriggerGet_Dtor(TriggerGet *triggerGet, int f)
{
    if (triggerGet) {
        triggerGet->vtable = TriggerGet_vtable;
        TriggerGet_ReleasePack(triggerGet);
        g_TriggerGet = 0;
        Task_Dtor((Task *)triggerGet, 0);
        if (f & 1)
            Mem_Free(triggerGet);
    }
}
