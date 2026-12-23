typedef struct {
    int f00;
    void *f04;
    char pad08[0x18];
    int f20;
} Mob;
typedef struct {
    char pad00[0x34];
    unsigned char f34;
    char pad35[0x13];
    Mob *f48;
    int f4C;
    int f50;
} Beginning;
extern "C" {
extern void *g_Sound;
extern int Pak_PendingCount(void);
extern void Beginning_LoadAssets(Beginning *);
extern int func_08805944(void);
extern void Mob_Play(Mob *, int, int, int);
extern void Sound_PlaySeIndex(void *, int, int, int, int, int);
extern int func_088E5E20(Mob *);
extern int Beginning_GetRemainingCount(Beginning *, int);
extern void Hud_SetRemainingDigits(Beginning *, int);
extern void func_088E6D64(Mob *);
extern void func_088E48E4(void *, int, int, int);
}
static inline void PlaySeB(int id, bool b) {
    Sound_PlaySeIndex(g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}
extern "C" void Beginning_Update(Beginning *a0) {
    switch (a0->f4C) {
    case 0:
        if (Pak_PendingCount() != 0) {
            return;
        }
        Beginning_LoadAssets(a0);
        a0->f4C = 10;
    case 10:
        switch (a0->f50) {
        case 10: {
            int s1 = 0;
            switch (func_08805944()) {
            case 1: s1 = 0; break;
            case 2: s1 = 1; break;
            case 3: s1 = 2; break;
            case 4: s1 = 3; break;
            case 5: s1 = 4; break;
            case 6: s1 = 5; break;
            case 7: s1 = 6; break;
            }
            Mob_Play(a0->f48, -1, s1, 0);
            PlaySeB(0x1CF, false);
            a0->f50 = 11;
            break;
        }
        case 11:
            if (a0->f48->f00 & 2) {
                Mob_Play(a0->f48, -1, 7, 0);
                a0->f50 = 12;
            }
            break;
        case 12:
            if (a0->f48->f00 & 2) {
                Mob_Play(a0->f48, -1, 9, 0);
                a0->f50 = 13;
                PlaySeB(0x1BA, false);
            }
            break;
        case 13: {
            int s1 = func_088E5E20(a0->f48);
            if (s1 != 0) {
                int s2 = a0->f48->f20 / 256;
                int s3 = Beginning_GetRemainingCount(a0, func_08805944() - 1);
                int d = Beginning_GetRemainingCount(a0, func_08805944()) - s3;
                Hud_SetRemainingDigits(a0, (int)((float)s3 + ((float)d / (float)s1) * (float)s2));
            }
            if (a0->f48->f00 & 2) {
                Mob_Play(a0->f48, -1, 8, 0);
                a0->f50 = 14;
            }
            break;
        }
        case 14:
            if (a0->f48->f00 & 2) {
                a0->f34 = 1;
                a0->f4C = 20;
                return;
            }
            break;
        }
        func_088E6D64(a0->f48);
        func_088E48E4(a0->f48->f04, 0, 0, 0);
        break;
    }
}
