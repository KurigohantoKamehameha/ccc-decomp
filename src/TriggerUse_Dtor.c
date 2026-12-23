#include "game/funcs.h"
#include "game/save.h"
#include "game/trigger_use.h"
extern char TriggerUse_vtable[1];
extern int g_TriggerUse;

void TriggerUse_Dtor(TriggerUse *o, int f)
{
    if (o) {
        o->vtable = TriggerUse_vtable;
        TriggerUse_ReleasePack(o);
        g_TriggerUse = 0;
        g_GameState.flags &= ~0x100000;
        List_Release(o, 0);
        if (f & 1)
            Mem_Free(o);
    }
}
