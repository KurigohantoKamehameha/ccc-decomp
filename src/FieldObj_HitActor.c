#include "game/field_obj.h"

typedef struct A A;
struct A { char p0[0xC]; int fC, f10, f14, f18, f1C; char p20[0x20]; int f40, f44; char p48[4]; int f4C; char p50[0x84]; int fD4; char pD8[0xC]; int fE4; char pE8[0x3CC - 0xE8]; int f3CC; char p3D0[0x930 - 0x3D0]; A *f930, *f934; char p938[0x10]; int *f948; char p94C[0x44]; char name[0x90]; char dmg[0x10]; };
extern const char D_089BDBCC[1]; extern int g_Camera;
int Actor_HasHitId(A *, int); void Actor_AddHitId(A *, int); int CharaId_IsEnemy(int); char *strstr(const char *, const char *); int Actor_IsTargetable(A *, int); int Actor_ApplyHpMpEffect(A *, int, int, int); void DungeonDamage_Show(void *, int, int, int, int); int func_0882AD94(A *); void Chara_AddMpRatio(A *, float); void Chara_AddHpRatio(A *, float); int Chara_GetMaxMp(A *); int Chara_GetMaxHp(A *); void FieldTrap_ShowBlast(A *); void Actor_SwapWithPartner(void *, void *, A *); void FieldTrap_ShowHit(A *); void ActorMgr_RequestHidden(int, int, int); void GameCamera_StartShakeEx(int, float, int, int, float, float, float, float, float); A *Actor_FindByKind(int); int Chara_GetLevel(A *); void Actor_SetAction(A *, int, int); int FieldStatus_GetFlags(void); void FieldTrap_SpawnStan(A *); int Chara_GetHp(A *); void Chara_SetHp(A *, int);
void FieldObj_HitActor(FieldObj *b, A *a);
void FieldObj_HitActor(FieldObj *b, A *a)
{
    int st = 0, fl = 0;
    if (a->f1C & 0x10000) return;
    if (Actor_HasHitId(a, b->fF8)) return;
    if (a->fC && !CharaId_IsEnemy(a->f14)) return;
    if (strstr(a->name, D_089BDBCC)) return;
    if ((b->flags & 0x400000) && a->f18) return;
    if (!(b->flags & 0x4000000)) {
        if (!Actor_IsTargetable(a, 1)) return;
        if (a->f14 == 0x72) return;
    }
    if (b->f10C != -1) {
        int d = Actor_ApplyHpMpEffect(a, b->f10C, b->f110, b->f11C);
        DungeonDamage_Show(a->dmg, d, -1, 0, 0);
        if ((a->f1C & 0x4000) && a->f934) { d = Actor_ApplyHpMpEffect(a->f934, b->f10C, b->f110, b->f11C); DungeonDamage_Show(a->f934->dmg, d, -1, 0, 0); }
    }
    switch (b->f10C) {
        case -1:
        if (((A *)b->f1B8)) {
            if (!func_0882AD94(a)) {
                if (!a->fC) {
                    Chara_AddMpRatio(a, -0.13f);
                    DungeonDamage_Show(a->dmg, (int)(Chara_GetMaxMp(a) * -0.13f), -1, 0, 0);
                    if (a->f934) {
                        Chara_AddHpRatio(a->f934, -0.13f);
                        DungeonDamage_Show(a->f934->dmg, (int)(Chara_GetMaxHp(a->f934) * -0.13f), -1, 0, 0);
                        Chara_AddMpRatio(a->f934, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(a);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(((char *)&b->position), ((A *)b->f1B8)->dmg, a);
                FieldTrap_ShowHit(a);
                fl = 0x8000;
            }
            ActorMgr_RequestHidden(0, 0xF, 0);
        }
        break;
        case 0x1D:
        st = 1;
        fl = 0x20;
        switch (b->fFC) {
            case 0: st = 0x11; break;
            case 1: st = 0x21; break;
        }
        a->f3CC -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (a->f1C & 0x14000) {
                a->fD4 = 0x96;
                if ((a->f1C & 0x4000) && a->f934) a->f934->fD4 = 0x96;
            }
            if (a->f40 & 0x30000) {
                if (a->f1C & 0x10000) {
                    if (a->f930) a->f930->f4C |= 0x200;
                } else {
                    a->f4C |= 0x200;
                }
            }
        }
        if (b->flags & 0x400000) {
            GameCamera_StartShakeEx(g_Camera, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (a->fC) {
            A *p = Actor_FindByKind(0);
            if (p) {
                if (Chara_GetLevel(p) - Chara_GetLevel(a) >= 5) {
                    if (!(*a->f948 & 0x8000)) {
                        a->f1C |= 0x80;
                        Actor_SetAction(a, 0x11, 0);
                    }
                    goto end;
                } else if (((A *)b->f1B8) && !((A *)b->f1B8)->f18 && (FieldStatus_GetFlags() & 0x80)) {
                    a->fE4 = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(a);
                } else {
                    a->fE4 = 0x96;
                    FieldTrap_SpawnStan(a);
                }
                if ((a->f1C & 0x4000) && a->f934) { a->f934->fE4 = a->fE4; FieldTrap_SpawnStan(a->f934); }
            }
        }
        end:
        a->f40 |= fl;
        a->f44 = st;
        if ((a->f1C & 0x4000) && a->f934) {
            a->f934->f40 |= fl;
            a->f934->f44 = st;
        }
        if ((a->f1C & 0x4000) && a->f934 && Chara_GetHp(a->f934) <= 0) Chara_SetHp(a->f934, 1);
    }
    if (b->flags & 0x4000000) a->f4C |= 0x80;
    else if (b->flags & 0x400000) a->f4C |= 0x40;
    b->flags |= 0x200;
    Actor_AddHitId(a, b->fF8);
}
