#include "game/mob.h"
#include "game/trigger_use.h"
extern "C" int Pak_PendingCount(void);
extern "C" void TriggerUse_LoadAssets(TriggerUse *);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void Mob_Update(Mob *);
extern "C" void Mob_UpdateParts(void *, int, int *, int *);
extern "C" void TriggerUse_PlaySe(TriggerUse *);

extern "C" void TriggerUse_Update(TriggerUse *o)
{
    switch (o->state) {
    case 0:
        if (Pak_PendingCount() != 0)
            break;
        TriggerUse_LoadAssets(o);
        o->state = 10;
    case 10:
        switch (o->step) {
        case 10:
            Mob_Play(((Mob *)o->mob), -1, 0, 0);
            o->step = 11;
            break;
        case 11:
            if (((Mob *)o->mob)->flags & 2) {
                o->done = 1;
                o->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)o->mob));
        Mob_UpdateParts(((Mob *)o->mob)->layout, 0, 0, 0);
        TriggerUse_PlaySe(o);
        break;
    }
}
