#include "game/battle.h"
#include "game/vec.h"
#include "game/actor.h"
#include "game/game_flags.h"
#include "game/skill_data_funcs.h"
#include "game/flag_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/mem_funcs.h"
#include "game/field_map_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/save.h"
#include "game/chara_ids.h"
#include "game/story_flags.h"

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
void Chara_FillMp(Actor *, unsigned char, int);
int Chara_GetExtraSkill(Actor *, int, int);
int Chara_GetMaxHp(Actor *);
int Chara_GetMaxMp(Actor *);
void Chara_SetHp(Actor *, int);
void Chara_SetMp(Actor *, int);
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

inline void Heal(Actor *actor)
{
    Chara_SetHp(actor, Chara_GetMaxHp(actor));
    Chara_SetMp(actor, Chara_GetMaxMp(actor));
}

int Battle_Load(BattleView *view)
{
    int res = 0;
    ((Gs *)&g_GameState)->flags |= GAME_DUNGEON;
    bool q = view->Has(0x10), p = (view->flags & 8) != 0;
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    H *h = (H *)BattleEffect_GetField(0);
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
            view->unitArray.u[i] = new Un(i);
            int c = view->unitParams[i];
            ok[i] = c != 0;
            BattleUnit_Load(view->unitArray.At(i), view->slotIds[i], view->paramIds[i] + view->paramOffsets[i], c, -1,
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
            view->unitArray.u[i] = 0;
    }
    BattleEffect_SetHouguFieldIds((int)snd, n);
    Battle_LoadStub(view);
    Battle_GetUnitPositions(view, 3, (UnitPosition *)pos);
    H *h2 = (H *)BattleEffect_GetField(0);
    for (int i = 0; i < 4; i++) {
        int has = view->unitArray.At(i) != 0;
        if (has) {
            BattleUnit *unit;
            if (h2) {
                unit = view->unitArray.At(i);
                unit->fieldLink = h2->link;
            }
            unit = view->unitArray.At(i);
            unit->position = pos[i];
            BattleUnit_Update(view->unitArray.At(i));
            if (i == 0 || i == 2) {
                unit = view->unitArray.At(i);
                unit->foeIndex = 1;
                BattleUnit_SetFoe(unit, 1);
            } else {
                unit = view->unitArray.At(i);
                unit->foeIndex = 0;
                BattleUnit_SetFoe(unit, 0);
            }
            if (i == 0) {
                BattleUnit_SetMaster(view->unitArray.At(i), 2);
                if (view->unitArray.At(2)) {
                    int a = (int)view->unitArray.At(2)->actor;
                    unit = view->unitArray.At(i);
                    unit->actor->leader = (Actor *)a;
                }
            } else if (i == 1) {
                BattleUnit_SetMaster(view->unitArray.At(i), 3);
                if (view->unitArray.At(3)) {
                    int a = (int)view->unitArray.At(3)->actor;
                    unit = view->unitArray.At(i);
                    unit->actor->leader = (Actor *)a;
                }
            }
            if (i == 2)
                BattleUnit_SetServant(view->unitArray.At(i), 0);
            else if (i == 3)
                BattleUnit_SetServant(view->unitArray.At(i), 1);
            if (!ok[i]) {
                unit = view->unitArray.At(i);
                Chara_FillMp(unit->actor, 1, 1);
            }
            if (i == 0) {
                if ((unit = view->unitArray.At(i), unit->kind) == 0x12) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) {
                        unit = view->unitArray.At(i);
                        int k = Chara_GetExtraSkill(unit->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x2D) {
                            BattleUnit *unit = view->unitArray.At(i);
                            if (unit->chargeLevel < 0xA) {
                                unit->chargeLevel++;
                                unit->chargeLevel = Cl6(unit->chargeLevel);
                            }
                        }
                    }
                } else if ((unit = view->unitArray.At(i), unit->kind) == 0x11) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) {
                        unit = view->unitArray.At(i);
                        int k = Chara_GetExtraSkill(unit->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x30) {
                            unit = view->unitArray.At(i);
                            unit->chainRateBonus = SkillData_Get10(k);
                        }
                    }
                }
            }
            if (i == 1) {
                if ((unit = view->unitArray.At(i), unit->kind) == 0x27 ||
                    (unit = view->unitArray.At(i), unit->kind) == 0x28)
                    view->forcedShot = 1;
                if ((unit = view->unitArray.At(i), unit->actor)->charaId == 0x55 ||
                    (unit = view->unitArray.At(i), unit->actor)->charaId == 0x56)
                    BattleUnit_TryAddEffect(view->unitArray.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    Battle_ResetCmds(view);
    Battle_StartBgm(view);
    if (Flag_Get(0x14BA))
        view->flags |= 0x1000;
    if (g_Battle->flags & 0x100000)
        view->effect = (int)EffectSystem_Create(0x22C300B, 1);
    if (view->flags & 0x200)
        BattleUnit_TryAddEffect(view->unitArray.At(1), 9, 0xFF, 0, 1, 1, 0, 0, 0);
    if (view->flags & 0x4000)
        BattleUnit_TryAddEffect(view->unitArray.At(1), 9, 0xFF, 0, 1, 2, 0, 0, 0);
    if (view->flags & 0x2000) {
        if (view->unitArray.At(0)->kind == CHARA_SABER)
            Flag_Set(FLAG_SABER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_ARCHER)
            Flag_Set(FLAG_ARCHER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_CASTER)
            Flag_Set(FLAG_CASTER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_GILGAMESH)
            Flag_Set(FLAG_GILGAMESH_SKILLS_OPEN, 1);
        BattleEffect_SetFieldSlot(3);
    }
    view->vsType = Battle_GetVsType(view);
    if (view->flags & 8) {
        for (int i = 0; i < 4; i++) {
            int has = view->unitArray.At(i) != 0;
            if (has) {
                BattleUnit *unit;
                unit = view->unitArray.At(i);
                Heal(unit->actor);
            }
        }
    } else if (view->flags & 0x30000) {
        if (Flag_Get(0x14B8))
            for (int i = 0; i < 4; i++)
                if (i != 0 && i != 2) {
                    BattleUnit *unit = view->unitArray.At(i);
                    if (unit) {
                        Actor *actor = unit->actor;
                        if (actor)
                            Heal(actor);
                    }
                }
    }
    for (int i = 0; i < 4; i++) {
        int has = view->unitArray.At(i) != 0;
        if (has) {
            BattleUnit_StartAction(view->unitArray.At(i), 0);
            BattleUnit_UpdateScript(view->unitArray.At(i));
        }
    }
    return res;
}
