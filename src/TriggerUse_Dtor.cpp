#include "game/save.h"
#include "game/trigger_use.h"
#include "game/game_flags.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/trigger_use_globals.h"

extern "C" {
extern char TriggerUse_vtable[1];

void TriggerUse_Dtor(TriggerUse *triggerUse, int f)
{
    if (triggerUse) {
        triggerUse->vtable = TriggerUse_vtable;
        TriggerUse_ReleasePack(triggerUse);
        g_TriggerUse = 0;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        Task_Dtor((Task *)triggerUse, 0);
        if (f & 1)
            Mem_Free(triggerUse);
    }
}
}
