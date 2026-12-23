#include "game/funcs.h"
typedef struct {
    int f00;
    char pad04[0x1C];
    int f20;
} Mob;
typedef struct {
    char pad00[0x48];
    Mob *f48;
    char pad4C[4];
    int f50;
    char pad54[0x5C];
    int fB0;
    int fB4;
    int fB8;
    int fBC;
    char padC0[0x1C0];
    unsigned char f280[1];
} Menu;
typedef struct {
    char pad00[0x54];
    int f54;
} Pad;
extern "C" {
extern void *g_Sound;
extern Pad g_Pad;
extern void Sound_PlaySeIndex(void *, int, int, int, int, int);
extern int Pad_IsMenuRepeat(Pad *, int);
extern void Choice_PositionCursor(Menu *);
extern void Task_SetEnabled(Menu *, int);
extern void MenuIndicator_Release(void *);
}
static inline bool Pad_Check(Pad *p) {
    return p->f54 == 0;
}
static inline void PlaySe(int id, int b) {
    Sound_PlaySeIndex(g_Sound, id, b, 0, 0x7F, 0x40);
}
static inline void PlaySeB(int id, bool b) {
    Sound_PlaySeIndex(g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}
static inline void PlaySe2(int b, int id) {
    Sound_PlaySeIndex(g_Sound, id, b, 0, 0x7F, 0x40);
}
extern "C" void Choice_UpdateInput(Menu *a0) {
    switch (a0->fB0) {
    case 0:
        Mob_Play((int)(a0->f48), -1, 3, 0);
        a0->fB0 = 1;
        break;
    case 1:
        if (a0->f48->f20 == 0x700) {
            PlaySeB(0xF, false);
        }
        if (a0->f48->f20 >= (a0->fBC << 8) + 0xF00 || (a0->f48->f00 & 2)) {
            a0->fB0 = 10;
        }
        break;
    case 10: {
        int moved = 0;
        if (Pad_Check(&g_Pad)) {
            if (a0->f280[a0->fB8]) {
                PlaySeB(7, true);
            } else {
                a0->fB0 = 0x14;
                PlaySeB(3, false);
                Mob_Play((int)(a0->f48), -1, 4, 0);
            }
        } else if (Pad_IsMenuRepeat(&g_Pad, 2) && a0->fBC >= 2) {
            a0->fB8--;
            if (a0->fB8 < 0) {
                a0->fB8 = a0->fBC - 1;
            }
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4) && a0->fBC >= 2) {
            a0->fB8++;
            if (a0->fB8 >= a0->fBC) {
                a0->fB8 = 0;
            }
            moved = 1;
        }
        if (moved) {
            Choice_PositionCursor(a0);
            PlaySeB(2, true);
        }
        break;
    }
    case 0x14:
        if (a0->f48->f00 & 2) {
            a0->fB4 |= 1;
            Task_SetEnabled(a0, 0);
            MenuIndicator_Release(&a0->f50);
        }
        break;
    }
}
