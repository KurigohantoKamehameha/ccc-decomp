#include "game/mob.h"
#include "game/beginning.h"
#include "game/hud_funcs.h"
#include "game/sound_funcs.h"
#include "game/day_funcs.h"
#include "game/mob_funcs.h"
#include "game/beginning_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"
extern "C" {
extern void *g_Sound;
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

void Beginning_Update(Beginning *a0)
{
    switch (a0->state) {
    case 0:
        if (Pak_PendingCount() != 0) {
            return;
        }
        Beginning_LoadAssets(a0);
        a0->state = 10;
    case 10:
        switch (a0->step) {
        case 10: {
            int s1 = 0;
            switch (Day_GetRound()) {
            case 1:
                s1 = 0;
                break;
            case 2:
                s1 = 1;
                break;
            case 3:
                s1 = 2;
                break;
            case 4:
                s1 = 3;
                break;
            case 5:
                s1 = 4;
                break;
            case 6:
                s1 = 5;
                break;
            case 7:
                s1 = 6;
                break;
            }
            Mob_Play(((Mob *)a0->mob), -1, s1, 0);
            PlaySeB(0x1CF, false);
            a0->step = 11;
            break;
        }
        case 11:
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 7, 0);
                a0->step = 12;
            }
            break;
        case 12:
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 9, 0);
                a0->step = 13;
                PlaySeB(0x1BA, false);
            }
            break;
        case 13: {
            int s1 = Mob_GetLength(((Mob *)a0->mob));
            if (s1 != 0) {
                int s2 = ((Mob *)a0->mob)->time / 256;
                int s3 = Beginning_GetRemainingCount(a0, Day_GetRound() - 1);
                int d = Beginning_GetRemainingCount(a0, Day_GetRound()) - s3;
                Hud_SetRemainingDigits(a0, (int)((float)s3 + ((float)d / (float)s1) * (float)s2));
            }
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 8, 0);
                a0->step = 14;
            }
            break;
        }
        case 14:
            if (((Mob *)a0->mob)->flags & 2) {
                a0->done = 1;
                a0->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)a0->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)a0->mob)->layout), 0, 0, 0);
        break;
    }
}
