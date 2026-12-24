#include "game/pad.h"
#include "game/mob.h"
#include "game/trigger_get.h"
#include "game/trigger_get_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

void TriggerGet_Update(TriggerGet *triggerGet)
{
    switch (triggerGet->state) {
    case 0:
        if (Pak_PendingCount())
            return;
        TriggerGet_LoadAssets(triggerGet);
        triggerGet->state = 10;
    case 10:
        switch (triggerGet->step) {
        case 10:
            Mob_Play(((Mob *)triggerGet->mob), -1, 0, 0);
            triggerGet->step = 11;
            break;
        case 11:
            if (((Mob *)triggerGet->mob)->flags & 2)
                triggerGet->step = 12;
            break;
        case 12:
            if (Idle()) {
                Mob_Play(((Mob *)triggerGet->mob), -1, 1, 0);
                triggerGet->step = 13;
            }
            break;
        case 13:
            if (((Mob *)triggerGet->mob)->flags & 2) {
                triggerGet->done = 1;
                triggerGet->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)triggerGet->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)triggerGet->mob)->layout), 0, 0, 0);
        if (triggerGet->step == 11)
            TriggerGet_PlaySe(triggerGet);
        break;
    }
}
