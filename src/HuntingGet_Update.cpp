#include "game/pad.h"
#include "game/mob.h"
#include "game/hunting_get.h"

extern "C" HuntingGet *g_HuntingGet;

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

extern "C" int Pak_PendingCount(void);
extern "C" void Hunting_LoadAssets2(HuntingGet *);
extern "C" int HuntingGet_GetMotion(HuntingGet *, int);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void Mob_Update(Mob *);
extern "C" void Mob_UpdateParts(void *, int, int, int);
extern "C" void HuntingGet_PlaySe(HuntingGet *);

extern "C" void HuntingGet_Update(HuntingGet *huntingGet)
{
    switch (huntingGet->phase) {
    case 0:
        if (Pak_PendingCount())
            return;
        Hunting_LoadAssets2(huntingGet);
        huntingGet->phase = 10;
    case 10:
        switch (huntingGet->step) {
        case 10:
            Mob_Play(((Mob *)huntingGet->mob), -1, HuntingGet_GetMotion(huntingGet, 0), 0);
            huntingGet->step = 11;
            break;
        case 11:
            if (((Mob *)huntingGet->mob)->flags & 2)
                huntingGet->step = 12;
            break;
        case 12: {
            bool go = false;
            if (Idle() && !(huntingGet->flags & 1))
                go = true;
            if (g_HuntingGet->flags & 2)
                go = true;
            if (go) {
                Mob_Play(((Mob *)huntingGet->mob), -1, HuntingGet_GetMotion(huntingGet, 1), 0);
                huntingGet->step = 13;
            }
            break;
        }
        case 13:
            if (((Mob *)huntingGet->mob)->flags & 2) {
                huntingGet->done = 1;
                huntingGet->phase = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)huntingGet->mob));
        Mob_UpdateParts(((Mob *)huntingGet->mob)->layout, 0, 0, 0);
        if (huntingGet->step == 11)
            HuntingGet_PlaySe(huntingGet);
        break;
    }
}
