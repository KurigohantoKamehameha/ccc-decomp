#include "game/funcs.h"
#include "game/save.h"
#include "game/trigger_use.h"
#include "game/game_flags.h"

extern "C" {
extern char TriggerUse_vtable[1];
extern int g_TriggerUse;

void TriggerUse_Dtor(TriggerUse *o, int f)
{
    if (o) {
        o->vtable = TriggerUse_vtable;
        TriggerUse_ReleasePack(o);
        g_TriggerUse = 0;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        Task_Dtor(o, 0);
        if (f & 1)
            Mem_Free(o);
    }
}
}
