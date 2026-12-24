#include "game/mob.h"
#include "game/trigger_use.h"
extern "C" int Pak_PendingCount(void);
extern "C" void TriggerUse_LoadAssets(TriggerUse *);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void Mob_Update(Mob *);
extern "C" void Mob_UpdateParts(void *, int, int *, int *);
extern "C" void TriggerUse_PlaySe(TriggerUse *);

extern "C" void TriggerUse_Update(TriggerUse *triggerUse)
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
        Mob_UpdateParts(((Mob *)triggerUse->mob)->layout, 0, 0, 0);
        TriggerUse_PlaySe(triggerUse);
        break;
    }
}
