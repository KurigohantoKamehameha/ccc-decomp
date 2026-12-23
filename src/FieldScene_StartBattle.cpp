#include "game/funcs.h"
#include "game/field_scene.h"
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
extern void ActorMgr_DeleteStepEffects(void);
extern void FieldEffect_Delete(void);
extern void func_08967D0C(FieldScene *);
extern int CharaParam_FindIndex(void);
extern void Chara_InitParams(Actor *, int, int, int);
extern void Event_ReleaseRes(void *);
extern int EnemyId_GetRank(int, int);
}
extern "C" void FieldScene_StartBattle(FieldScene *a0, Actor *a1, Actor *a2, int a3, int a4) {
    if (a0->flags & 0x400) {
        return;
    }
    Sound_StopStream(g_Sound);
    ActorMgr_DeleteStepEffects();
    if (a2->f1BC0) {
        FieldEffect_Delete();
        a2->f1BC0 = 0;
    }
    a0->trapFlags &= ~0x4200;
    a0->f1CC = 0;
    a0->trapFlags = a3 | a0->trapFlags;
    g_GameState.f04 &= ~0x2002;
    a0->trapFlags &= ~0x30000;
    if (!a4) {
        g_GameState.f04 |= 2;
        a0->trapFlags |= 0x10000;
    } else {
        g_GameState.f04 |= 0x2000;
        a0->trapFlags |= 0x20000;
    }
    func_08967D0C(a0);
    if (a2->fE4) {
        if (a2->f44 & 0x40) {
            a0->trapFlags |= 0x4000;
        } else {
            a0->trapFlags |= 0x200;
        }
    }
    a0->f160 = -1;
    if (a1->f934) {
        a0->f1DC[0] = a1->f934->f1B8C;
        a0->f178[0] = a1->f934->f1B90;
        a0->f1A8[0] = a1->f934->fA9C;
        a0->f1B8[0] = a1->f934->fAA0;
        a0->enemyIds[0] = a1->f934->f14;
    }
    if (a2->f934) {
        a0->f1DC[1] = a2->f934->f1B8C;
        a0->f178[1] = a2->f934->f1B90;
        a0->f1A8[1] = a2->f934->fA9C;
        a0->f1B8[1] = a2->f934->fAA0;
    } else {
        a0->f1DC[1] = a2->f1B8C;
        a0->f1A8[1] = a2->fA9C;
        a0->f1B8[1] = a2->fAA0;
        if (a2->f1BC4 != -1) {
            int r = CharaParam_FindIndex();
            a2->f1B90 = r;
            Chara_InitParams(a2, 1, 0, 0);
            int m = a2->f1B8C;
            a0->f178[1] = r;
            a0->f1DC[1] = m;
            a0->enemyIds[1] = a2->f1BC4;
        } else {
            a0->f178[1] = a2->f1B90;
            a0->enemyIds[1] = a2->f14;
        }
    }
    if (a1->f930) {
        a0->f1DC[2] = a1->f930->f1B8C;
        a0->f178[2] = a1->f930->f1B90;
        a0->f1A8[2] = a1->f930->fA9C;
        a0->f1B8[2] = a1->f930->fAA0;
    } else if (a1->f934) {
        a0->f1DC[2] = a1->f1B8C;
        a0->f178[2] = a1->f1B90;
        a0->f1A8[2] = a1->fA9C;
        a0->f1B8[2] = a1->fAA0;
    } else {
        a0->f1DC[2] = 0;
        a0->f178[2] = -1;
        a0->f1A8[2] = 1;
        a0->f1B8[2] = -1;
    }
    if (a2->f930) {
        a0->f1DC[3] = a2->f930->f1B8C;
        a0->f178[3] = a2->f930->f1B90;
        a0->f1A8[3] = a2->f930->fA9C;
        a0->f1B8[3] = a2->f930->fAA0;
    } else if (a2->f934) {
        a0->f1DC[3] = a2->f1B8C;
        a0->f178[3] = a2->f1B90;
        a0->f1A8[3] = a2->fA9C;
        a0->f1B8[3] = a2->fAA0;
    } else {
        a0->f1DC[3] = 0;
        a0->f178[3] = -1;
        a0->f1A8[3] = 1;
        a0->f1B8[3] = -1;
    }
    if (a4) {
        void *ev = (void *)(Event_Get());
        if (ev) {
            Event_ReleaseRes(ev);
        }
    }
    a0->f160 = -1;
    a0->f64 = EnemyId_GetRank(a2->f1B90, a2->f14);
    a0->enemyKind = a2->f0C;
    if (a1->f0C == 0 || a1->f0C == 1) {
        g_Save.f78++;
        g_Save.f78 = g_Save.f78 > 999999 ? 999999 : g_Save.f78;
    }
}
