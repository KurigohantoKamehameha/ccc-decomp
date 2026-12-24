#include "game/mob.h"
#include "game/trigger_use.h"
#include "game/trigger_use_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"

void TriggerUse_Update(TriggerUse *triggerUse)
{
    switch (triggerUse->state) {
    case 0:
        if (Pak_PendingCount() != 0)
            break;
        TriggerUse_LoadAssets(triggerUse);
        triggerUse->state = 10;
    case 10:
        switch (triggerUse->step) {
        case 10:
            Mob_Play(((Mob *)triggerUse->mob), -1, 0, 0);
            triggerUse->step = 11;
            break;
        case 11:
            if (((Mob *)triggerUse->mob)->flags & 2) {
                triggerUse->done = 1;
                triggerUse->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)triggerUse->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)triggerUse->mob)->layout), 0, 0, 0);
        TriggerUse_PlaySe(triggerUse);
        break;
    }
}
