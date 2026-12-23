#include "game/funcs.h"
typedef struct Actor {
    char pad00[0xC];
    int f0C;
    char pad10[4];
    int f14;
    char pad18[0x2C];
    int f44;
    char pad48[0x9C];
    int fE4;
    char padE8[0x848];
    struct Actor *f930;
    struct Actor *f934;
    char pad938[0x164];
    int fA9C;
    int fAA0;
    char padAA4[0x10E8];
    int f1B8C;
    int f1B90;
    char pad1B94[0x2C];
    int f1BC0;
    int f1BC4;
} Actor;
typedef struct {
    char pad00[0x48];
    int f48;
    char pad4C[0x18];
    int f64;
    int f68;
    char pad6C[0xF4];
    int f160;
    int f164;
    int f168;
    int f16C;
    char pad170[8];
    int f178;
    int f17C;
    int f180;
    int f184;
    char pad188[0x20];
    int f1A8;
    int f1AC;
    int f1B0;
    int f1B4;
    int f1B8;
    int f1BC;
    int f1C0;
    int f1C4;
    char pad1C8[4];
    int f1CC;
    char pad1D0[0xC];
    int f1DC;
    int f1E0;
    int f1E4;
    int f1E8;
} Field;
typedef struct {
    int f00;
    int f04;
} GameState;
typedef struct {
    char pad00[0x78];
    int f78;
} Save;
extern "C" {
extern void *g_Sound;
extern GameState g_GameState;
extern Save g_Save;
extern void Sound_StopStream(void *);
extern void func_088180B8(void);
extern void FieldEffect_Delete(void);
extern void func_08967D0C(Field *);
extern int func_08823EF8(void);
extern void func_08829348(Actor *, int, int, int);
extern void Event_ReleaseRes(void *);
extern int func_088337EC(int, int);
}
extern "C" void FieldScene_StartBattle(Field *a0, Actor *a1, Actor *a2, int a3, int a4) {
    if (a0->f48 & 0x400) {
        return;
    }
    Sound_StopStream(g_Sound);
    func_088180B8();
    if (a2->f1BC0) {
        FieldEffect_Delete();
        a2->f1BC0 = 0;
    }
    a0->f164 &= ~0x4200;
    a0->f1CC = 0;
    a0->f164 = a3 | a0->f164;
    g_GameState.f04 &= ~0x2002;
    a0->f164 &= ~0x30000;
    if (!a4) {
        g_GameState.f04 |= 2;
        a0->f164 |= 0x10000;
    } else {
        g_GameState.f04 |= 0x2000;
        a0->f164 |= 0x20000;
    }
    func_08967D0C(a0);
    if (a2->fE4) {
        if (a2->f44 & 0x40) {
            a0->f164 |= 0x4000;
        } else {
            a0->f164 |= 0x200;
        }
    }
    a0->f160 = -1;
    if (a1->f934) {
        a0->f1DC = a1->f934->f1B8C;
        a0->f178 = a1->f934->f1B90;
        a0->f1A8 = a1->f934->fA9C;
        a0->f1B8 = a1->f934->fAA0;
        a0->f168 = a1->f934->f14;
    }
    if (a2->f934) {
        a0->f1E0 = a2->f934->f1B8C;
        a0->f17C = a2->f934->f1B90;
        a0->f1AC = a2->f934->fA9C;
        a0->f1BC = a2->f934->fAA0;
    } else {
        a0->f1E0 = a2->f1B8C;
        a0->f1AC = a2->fA9C;
        a0->f1BC = a2->fAA0;
        if (a2->f1BC4 != -1) {
            int r = func_08823EF8();
            a2->f1B90 = r;
            func_08829348(a2, 1, 0, 0);
            int m = a2->f1B8C;
            a0->f17C = r;
            a0->f1E0 = m;
            a0->f16C = a2->f1BC4;
        } else {
            a0->f17C = a2->f1B90;
            a0->f16C = a2->f14;
        }
    }
    if (a1->f930) {
        a0->f1E4 = a1->f930->f1B8C;
        a0->f180 = a1->f930->f1B90;
        a0->f1B0 = a1->f930->fA9C;
        a0->f1C0 = a1->f930->fAA0;
    } else if (a1->f934) {
        a0->f1E4 = a1->f1B8C;
        a0->f180 = a1->f1B90;
        a0->f1B0 = a1->fA9C;
        a0->f1C0 = a1->fAA0;
    } else {
        a0->f1E4 = 0;
        a0->f180 = -1;
        a0->f1B0 = 1;
        a0->f1C0 = -1;
    }
    if (a2->f930) {
        a0->f1E8 = a2->f930->f1B8C;
        a0->f184 = a2->f930->f1B90;
        a0->f1B4 = a2->f930->fA9C;
        a0->f1C4 = a2->f930->fAA0;
    } else if (a2->f934) {
        a0->f1E8 = a2->f1B8C;
        a0->f184 = a2->f1B90;
        a0->f1B4 = a2->fA9C;
        a0->f1C4 = a2->fAA0;
    } else {
        a0->f1E8 = 0;
        a0->f184 = -1;
        a0->f1B4 = 1;
        a0->f1C4 = -1;
    }
    if (a4) {
        void *ev = (void *)(Event_Get());
        if (ev) {
            Event_ReleaseRes(ev);
        }
    }
    a0->f160 = -1;
    a0->f64 = func_088337EC(a2->f1B90, a2->f14);
    a0->f68 = a2->f0C;
    if (a1->f0C == 0 || a1->f0C == 1) {
        g_Save.f78++;
        g_Save.f78 = g_Save.f78 > 999999 ? 999999 : g_Save.f78;
    }
}
