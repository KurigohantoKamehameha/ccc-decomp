#include "game/mob.h"
#include "game/beginning.h"
extern "C" {
extern void *g_Sound;
extern int Pak_PendingCount(void);
extern void Beginning_LoadAssets(Beginning *);
extern int Day_GetRound(void);
extern void Mob_Play(Mob *, int, int, int);
extern void Sound_PlaySeIndex(void *, int, int, int, int, int);
extern int Mob_GetLength(Mob *);
extern int Beginning_GetRemainingCount(Beginning *, int);
extern void Hud_SetRemainingDigits(Beginning *, int);
extern void Mob_Update(Mob *);
extern void Mob_UpdateParts(void *, int, int, int);
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex(g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

extern "C" void Beginning_Update(Beginning *a0)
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
        Mob_UpdateParts(((Mob *)a0->mob)->layout, 0, 0, 0);
        break;
    }
}
