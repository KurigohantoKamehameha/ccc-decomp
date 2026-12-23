#include "game/funcs.h"
#include "game/save.h"
#include "game/trigger_use.h"
extern char D_08A2CDA0[1];
extern int D_08A29448;

void TriggerUse_Dtor(TriggerUse *o, int f)
{
    if (o) {
        o->vtable = D_08A2CDA0;
        TriggerUse_ReleasePack(o);
        D_08A29448 = 0;
        g_GameState.flags &= ~0x100000;
        List_Release(o, 0);
        if (f & 1)
            Mem_Free(o);
    }
}
