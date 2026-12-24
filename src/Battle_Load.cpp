#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/vec.h"
#include "game/actor.h"
struct BattleView : Battle {
    bool Has(int m) const { return (flags & m) != 0; }
};




struct H { char pad0[0x74]; int f74; };

struct Gs { char pad0[0x4]; int f4; };
extern "C" { extern Gs g_GameState; void BattleEffect_SetFieldSlot(int); void BattleEffect_SetBaseFieldSlot(int); H *BattleEffect_GetField(int); void FieldMap_Load(H *, int, bool, bool); void *Mem_New(int); void BattleUnit_Ctor(void *, int); void BattleUnit_Load(BattleUnit *, int, int, int, int, int, int);
void BattleEffect_SetHouguFieldIds(int *, int); void func_0884EBA8(BattleView *); void Battle_GetUnitPositions(BattleView *, int, Vec3WA *); void BattleUnit_Update(BattleUnit *); void BattleUnit_SetFoe(BattleUnit *, int); void BattleUnit_SetMaster(BattleUnit *, int); void BattleUnit_SetServant(BattleUnit *, int); void Chara_FillMp(Actor *, int, int); int Chara_GetExtraSkill(Actor *, int, int);
int SkillData_Get0E(int); int SkillData_Get12(int); int SkillData_Get10(int); void BattleUnit_TryAddEffect(BattleUnit *, int, int, int, int, int, int, int, int); void Battle_ResetCmds(BattleView *); void Battle_StartBgm(BattleView *); int Flag_Get(int); void Flag_Set(int, int); int EffectSystem_Create(int, int); int Battle_GetVsType(BattleView *);
int Chara_GetMaxHp(Actor *); int Chara_GetMaxMp(Actor *); void Chara_SetHp(Actor *, int); void Chara_SetMp(Actor *, int); void BattleUnit_StartAction(BattleUnit *, int); void BattleUnit_UpdateScript(BattleUnit *); }
struct Un : BattleUnit { Un(int i) { BattleUnit_Ctor(this, i); } void *operator new(unsigned n) { return Mem_New(n); } };
inline int Cl6(int v) { int r = 0; bool n = v < 0; if (!n) { r = 6; if (!(r < v)) r = v; } return r; }
inline void Heal(Actor *a) { Chara_SetHp(a, Chara_GetMaxHp(a)); Chara_SetMp(a, Chara_GetMaxMp(a)); }
extern "C" int Battle_Load(BattleView *s)
{
    int res = 0; g_GameState.f4 |= 0x40; bool q = s->Has(0x10), p = (s->flags & 8) != 0; BattleEffect_SetFieldSlot(0); BattleEffect_SetBaseFieldSlot(0); H *h = BattleEffect_GetField(0); if (h) FieldMap_Load(h, s->fB8, q, p);
    unsigned char ok[4]; int snd[2]; Vec3WA pos[4]; snd[0] = -1; snd[1] = -1; int n = 0;
    for (int i = 0; i < 4; i++) {
        if (s->slotIds[i] != -1) {
            s->units.u[i] = new Un(i);
            int c = s->fCC[i]; ok[i] = c != 0; BattleUnit_Load(s->units.At(i), s->slotIds[i], s->f68[i] + s->f78[i], c, -1, s->fA8[i], s->f98[i]);
            if (s->slotIds[i] == 0x11) snd[n++] = 0xAA; else if (s->slotIds[i] == 0x12) snd[n++] = 0xAB; else if (s->slotIds[i] == 0x13) snd[n++] = 0xAC; else if (s->slotIds[i] == 0x14) snd[n++] = 0xAD; else if (s->slotIds[i] == 0x21) snd[n++] = 0xAE; else if (s->slotIds[i] == 0x2D) snd[n++] = 0xAF;
        } else s->units.u[i] = 0;
    }
    BattleEffect_SetHouguFieldIds(snd, n); func_0884EBA8(s); Battle_GetUnitPositions(s, 3, pos);
    H *h2 = BattleEffect_GetField(0);
    for (int i = 0; i < 4; i++) {
        int has = s->units.At(i) != 0; if (has) {
            BattleUnit *u;
            if (h2) { u = s->units.At(i); u->fieldLink = h2->f74; }
            u = s->units.At(i); u->position = pos[i];
            BattleUnit_Update(s->units.At(i));
            if (i == 0 || i == 2) { u = s->units.At(i); u->fE4 = 1; BattleUnit_SetFoe(u, 1); }
            else { u = s->units.At(i); u->fE4 = 0; BattleUnit_SetFoe(u, 0); }
            if (i == 0) { BattleUnit_SetMaster(s->units.At(i), 2); if (s->units.At(2)) { int a = (int)s->units.At(2)->actor; u = s->units.At(i); u->actor->leader = (Actor *)a; } }
            else if (i == 1) { BattleUnit_SetMaster(s->units.At(i), 3); if (s->units.At(3)) { int a = (int)s->units.At(3)->actor; u = s->units.At(i); u->actor->leader = (Actor *)a; } }
            if (i == 2) BattleUnit_SetServant(s->units.At(i), 0); else if (i == 3) BattleUnit_SetServant(s->units.At(i), 1);
            if (!ok[i]) { u = s->units.At(i); Chara_FillMp(u->actor, 1, 1); }
            if (i == 0) {
                if ((u = s->units.At(i), u->kind) == 0x12) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) { u = s->units.At(i); int k = Chara_GetExtraSkill(u->actor, j, z); if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x2D) { BattleUnit *a = s->units.At(i); if (a->f1144 < 0xA) { a->f1144++; a->f1144 = Cl6(a->f1144); } } }
                } else if ((u = s->units.At(i), u->kind) == 0x11) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) { u = s->units.At(i); int k = Chara_GetExtraSkill(u->actor, j, z); if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x30) { u = s->units.At(i); u->f1258 = SkillData_Get10(k); } }
                }
            }
            if (i == 1) {
                if ((u = s->units.At(i), u->kind) == 0x27 || (u = s->units.At(i), u->kind) == 0x28) s->forcedShot = 1;
                if ((u = s->units.At(i), u->actor)->charaId == 0x55 || (u = s->units.At(i), u->actor)->charaId == 0x56) BattleUnit_TryAddEffect(s->units.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    Battle_ResetCmds(s); Battle_StartBgm(s);
    if (Flag_Get(0x14BA)) s->flags |= 0x1000;
    if (g_Battle->flags & 0x100000) s->f438 = EffectSystem_Create(0x22C300B, 1);
    if (s->flags & 0x200) BattleUnit_TryAddEffect(s->units.At(1), 9, 0xFF, 0, 1, 1, 0, 0, 0);
    if (s->flags & 0x4000) BattleUnit_TryAddEffect(s->units.At(1), 9, 0xFF, 0, 1, 2, 0, 0, 0);
    if (s->flags & 0x2000) {
        if (s->units.At(0)->kind == 0x11) Flag_Set(0x1F, 1); else if (s->units.At(0)->kind == 0x12) Flag_Set(0x20, 1); else if (s->units.At(0)->kind == 0x13) Flag_Set(0x21, 1); else if (s->units.At(0)->kind == 0x14) Flag_Set(0x22, 1);
        BattleEffect_SetFieldSlot(3);
    }
    s->vsType = Battle_GetVsType(s);
    if (s->flags & 8) { for (int i = 0; i < 4; i++) { int has = s->units.At(i) != 0; if (has) { BattleUnit *u; u = s->units.At(i); Heal(u->actor); } } }
    else if (s->flags & 0x30000) { if (Flag_Get(0x14B8)) for (int i = 0; i < 4; i++) if (i != 0 && i != 2) { BattleUnit *u = s->units.At(i); if (u) { Actor *a = u->actor; if (a) Heal(a); } } }
    for (int i = 0; i < 4; i++) { int has = s->units.At(i) != 0; if (has) { BattleUnit_StartAction(s->units.At(i), 0); BattleUnit_UpdateScript(s->units.At(i)); } }
    return res;
}
