#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/vec.h"
#include "game/actor.h"
#include "game/game_flags.h"

struct BattleView : Battle {
    bool Has(int m) const { return (flags & m) != 0; }
};

struct H {
    char pad0[0x74];
    int link;
};

struct Gs {
    char pad0[0x4];
    int flags;
};

extern "C" {
extern Gs g_GameState;
void BattleEffect_SetFieldSlot(int);
void BattleEffect_SetBaseFieldSlot(int);
H *BattleEffect_GetField(int);
void FieldMap_Load(H *, int, bool, bool);
void *Mem_New(int);
void BattleUnit_Ctor(void *, int);
void BattleUnit_Load(BattleUnit *, int, int, int, int, int, int);
void BattleEffect_SetHouguFieldIds(int *, int);
void Battle_LoadStub(BattleView *);
void Battle_GetUnitPositions(BattleView *, int, Vec3WA *);
void BattleUnit_Update(BattleUnit *);
void BattleUnit_SetFoe(BattleUnit *, int);
void BattleUnit_SetMaster(BattleUnit *, int);
void BattleUnit_SetServant(BattleUnit *, int);
void Chara_FillMp(Actor *, int, int);
int Chara_GetExtraSkill(Actor *, int, int);
int SkillData_Get0E(int);
int SkillData_Get12(int);
int SkillData_Get10(int);
void BattleUnit_TryAddEffect(BattleUnit *, int, int, int, int, int, int, int, int);
void Battle_ResetCmds(BattleView *);
void Battle_StartBgm(BattleView *);
int Flag_Get(int);
void Flag_Set(int, int);
int EffectSystem_Create(int, int);
int Battle_GetVsType(BattleView *);
int Chara_GetMaxHp(Actor *);
int Chara_GetMaxMp(Actor *);
void Chara_SetHp(Actor *, int);
void Chara_SetMp(Actor *, int);
void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_UpdateScript(BattleUnit *);
}

struct Un : BattleUnit {
    Un(int i) { BattleUnit_Ctor(this, i); }

    void *operator new(unsigned n) { return Mem_New(n); }
};

inline int Cl6(int v)
{
    int r = 0;
    bool n = v < 0;
    if (!n) {
        r = 6;
        if (!(r < v))
            r = v;
    }
    return r;
}

inline void Heal(Actor *a)
{
    Chara_SetHp(a, Chara_GetMaxHp(a));
    Chara_SetMp(a, Chara_GetMaxMp(a));
}

extern "C" int Battle_Load(BattleView *view)
{
    int res = 0;
    g_GameState.flags |= GAME_DUNGEON;
    bool q = view->Has(0x10), p = (view->flags & 8) != 0;
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    H *h = BattleEffect_GetField(0);
    if (h)
        FieldMap_Load(h, view->battleArea, q, p);
    unsigned char ok[4];
    int snd[2];
    Vec3WA pos[4];
    snd[0] = -1;
    snd[1] = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (view->slotIds[i] != -1) {
            view->units.u[i] = new Un(i);
            int c = view->unitParams[i];
            ok[i] = c != 0;
            BattleUnit_Load(view->units.At(i), view->slotIds[i], view->paramIds[i] + view->paramOffsets[i], c, -1,
                view->costumes[i], view->modelVariants[i]);
            if (view->slotIds[i] == 0x11)
                snd[n++] = 0xAA;
            else if (view->slotIds[i] == 0x12)
                snd[n++] = 0xAB;
            else if (view->slotIds[i] == 0x13)
                snd[n++] = 0xAC;
            else if (view->slotIds[i] == 0x14)
                snd[n++] = 0xAD;
            else if (view->slotIds[i] == 0x21)
                snd[n++] = 0xAE;
            else if (view->slotIds[i] == 0x2D)
                snd[n++] = 0xAF;
        } else
            view->units.u[i] = 0;
    }
    BattleEffect_SetHouguFieldIds(snd, n);
    Battle_LoadStub(view);
    Battle_GetUnitPositions(view, 3, pos);
    H *h2 = BattleEffect_GetField(0);
    for (int i = 0; i < 4; i++) {
        int has = view->units.At(i) != 0;
        if (has) {
            BattleUnit *u;
            if (h2) {
                u = view->units.At(i);
                u->fieldLink = h2->link;
            }
            u = view->units.At(i);
            u->position = pos[i];
            BattleUnit_Update(view->units.At(i));
            if (i == 0 || i == 2) {
                u = view->units.At(i);
                u->foeIndex = 1;
                BattleUnit_SetFoe(u, 1);
            } else {
                u = view->units.At(i);
                u->foeIndex = 0;
                BattleUnit_SetFoe(u, 0);
            }
            if (i == 0) {
                BattleUnit_SetMaster(view->units.At(i), 2);
                if (view->units.At(2)) {
                    int a = (int)view->units.At(2)->actor;
                    u = view->units.At(i);
                    u->actor->leader = (Actor *)a;
                }
            } else if (i == 1) {
                BattleUnit_SetMaster(view->units.At(i), 3);
                if (view->units.At(3)) {
                    int a = (int)view->units.At(3)->actor;
                    u = view->units.At(i);
                    u->actor->leader = (Actor *)a;
                }
            }
            if (i == 2)
                BattleUnit_SetServant(view->units.At(i), 0);
            else if (i == 3)
                BattleUnit_SetServant(view->units.At(i), 1);
            if (!ok[i]) {
                u = view->units.At(i);
                Chara_FillMp(u->actor, 1, 1);
            }
            if (i == 0) {
                if ((u = view->units.At(i), u->kind) == 0x12) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) {
                        u = view->units.At(i);
                        int k = Chara_GetExtraSkill(u->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x2D) {
                            BattleUnit *a = view->units.At(i);
                            if (a->chargeLevel < 0xA) {
                                a->chargeLevel++;
                                a->chargeLevel = Cl6(a->chargeLevel);
                            }
                        }
                    }
                } else if ((u = view->units.At(i), u->kind) == 0x11) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) {
                        u = view->units.At(i);
                        int k = Chara_GetExtraSkill(u->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x30) {
                            u = view->units.At(i);
                            u->chainRateBonus = SkillData_Get10(k);
                        }
                    }
                }
            }
            if (i == 1) {
                if ((u = view->units.At(i), u->kind) == 0x27 || (u = view->units.At(i), u->kind) == 0x28)
                    view->forcedShot = 1;
                if ((u = view->units.At(i), u->actor)->charaId == 0x55 ||
                    (u = view->units.At(i), u->actor)->charaId == 0x56)
                    BattleUnit_TryAddEffect(view->units.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    Battle_ResetCmds(view);
    Battle_StartBgm(view);
    if (Flag_Get(0x14BA))
        view->flags |= 0x1000;
    if (g_Battle->flags & 0x100000)
        view->effect = EffectSystem_Create(0x22C300B, 1);
    if (view->flags & 0x200)
        BattleUnit_TryAddEffect(view->units.At(1), 9, 0xFF, 0, 1, 1, 0, 0, 0);
    if (view->flags & 0x4000)
        BattleUnit_TryAddEffect(view->units.At(1), 9, 0xFF, 0, 1, 2, 0, 0, 0);
    if (view->flags & 0x2000) {
        if (view->units.At(0)->kind == 0x11)
            Flag_Set(0x1F, 1);
        else if (view->units.At(0)->kind == 0x12)
            Flag_Set(0x20, 1);
        else if (view->units.At(0)->kind == 0x13)
            Flag_Set(0x21, 1);
        else if (view->units.At(0)->kind == 0x14)
            Flag_Set(0x22, 1);
        BattleEffect_SetFieldSlot(3);
    }
    view->vsType = Battle_GetVsType(view);
    if (view->flags & 8) {
        for (int i = 0; i < 4; i++) {
            int has = view->units.At(i) != 0;
            if (has) {
                BattleUnit *u;
                u = view->units.At(i);
                Heal(u->actor);
            }
        }
    } else if (view->flags & 0x30000) {
        if (Flag_Get(0x14B8))
            for (int i = 0; i < 4; i++)
                if (i != 0 && i != 2) {
                    BattleUnit *u = view->units.At(i);
                    if (u) {
                        Actor *a = u->actor;
                        if (a)
                            Heal(a);
                    }
                }
    }
    for (int i = 0; i < 4; i++) {
        int has = view->units.At(i) != 0;
        if (has) {
            BattleUnit_StartAction(view->units.At(i), 0);
            BattleUnit_UpdateScript(view->units.At(i));
        }
    }
    return res;
}
