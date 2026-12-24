#include "game/pad.h"
#include "game/mob.h"
#include "game/trigger_get.h"
extern "C" int Pak_PendingCount(void);
extern "C" void TriggerGet_LoadAssets(TriggerGet *);
extern "C" void Mob_Play(Mob *, int, int, int);

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

extern "C" void Mob_Update(Mob *);
extern "C" void Mob_UpdateParts(void *, int, int, int);
extern "C" void TriggerGet_PlaySe(TriggerGet *);

extern "C" void TriggerGet_Update(TriggerGet *a)
{
    switch (a->state) {
    case 0:
        if (Pak_PendingCount())
            return;
        TriggerGet_LoadAssets(a);
        a->state = 10;
    case 10:
        switch (a->step) {
        case 10:
            Mob_Play(((Mob *)a->mob), -1, 0, 0);
            a->step = 11;
            break;
        case 11:
            if (((Mob *)a->mob)->flags & 2)
                a->step = 12;
            break;
        case 12:
            if (Idle()) {
                Mob_Play(((Mob *)a->mob), -1, 1, 0);
                a->step = 13;
            }
            break;
        case 13:
            if (((Mob *)a->mob)->flags & 2) {
                a->done = 1;
                a->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)a->mob));
        Mob_UpdateParts(((Mob *)a->mob)->layout, 0, 0, 0);
        if (a->step == 11)
            TriggerGet_PlaySe(a);
        break;
    }
}
