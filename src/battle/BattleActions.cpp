#include "game/battle.h"
#include "game/battle_action_funcs.h"
#include "game/battle_camera.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_funcs.h"
#include "game/battle_globals.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_state_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_globals.h"
#include "game/cha_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/effect_system_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/hud_help_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/player_globals.h"
#include "game/rng.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/unit_pattern_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
int func_08821E40(int);
void Action_GetTargets(int *, int *, int *);
extern const char s_skl_name_pc_2[1], s_skl_name_enm_2[1];
}

unsigned int Battle_GetActionTime(unsigned int param_1, unsigned int *param_2)
{
    int new_var;
    new_var = 0;
    switch (param_1) {
    case 9:
        return *param_2;

    case 10:
        return param_2[1];

    case 0xb:
        return param_2[2];

    case 0xc:
        return param_2[3];

    case 0xd:
        return param_2[4];

    case 0xe:
        return param_2[5];

    case 0xf:
        return param_2[6];

    case 0x10:
        return param_2[7];

    case 0x11:
        return param_2[8];

    default:
        return new_var;
    }
}

struct T {
    int kind[2];
    int type[2];
};

void Battle_PlayExtraAttackTalk(int act, int who, BattleUnit *self, BattleUnit *other)
{
    if (self && other) {
        T z_t;
        T *w2 = &z_t;
        int o = who == 0;
        w2->kind[who] = self->kind;
        w2->kind[o] = other->kind;
        w2->type[who] = Chara_GetKind(self->actor);
        w2->type[o] = Chara_GetKind(other->actor);
        BattleUnit *tgt = 0;
        int msg = -1;
        if (z_t.type[0] == 1 && !func_08821E40(z_t.kind[0])) {
            Rng er;
            if (who == 0) {
                int sel = -1;
                if (z_t.type[1] == 1) {
                    if (act == 2 && er.Next() % 2 == 0)
                        sel = 0;
                    else if (other->master) {
                        if (BattleUnit_IsServant(other))
                            sel = er.Next() % 2 + 1;
                        else {
                            sel = 1;
                        }
                    } else if (BattleUnit_IsServant(other))
                        sel = 2;
                } else if (z_t.kind[1] == 0x65 && other->master) {
                    int x = 0;
                    if (act != 2 || er.Next() % 2)
                        x = 1;
                    sel = x;
                } else if (act == 2)
                    sel = 0;
                if (sel == 0) {
                    tgt = self;
                    msg = 10;
                } else if (sel == 1 || sel == 2) {
                    tgt = other;
                    if (sel == 1)
                        tgt = other->master;
                    msg = act == 1 ? 11 : 12;
                }
            } else if (who == 1) {
                int sel;
                if (z_t.type[1] == 1) {
                    if (self->master) {
                        sel = (BattleUnit_IsServant(self)) ? er.Next() % 2 : 0;
                    } else {
                        sel = 0;
                    }
                } else {
                    sel = 0;
                    if (z_t.kind[1] == 0x65 && other->master)
                        sel = 1;
                }
                if (sel == 0) {
                    tgt = other;
                    msg = act == 1 ? 11 : 12;
                } else if (sel == 1) {
                    tgt = self->master;
                    msg = act == 1 ? 0x17 : 0x18;
                }
            }
        }
        if (tgt && msg != -1)
            BattleUnit_PlayVoice(tgt, msg, 0);
    }
}

int Battle_UpdateAction(Battle *battle)
{
    int result = 0;
    battle->phase = 5;
    if (battle->stateFlags & 1) {
        Battle_ResolveAction(battle);
    } else if (battle->stateFlags & 2) {
        result = Battle_UpdateUnitActions(battle);
    } else if ((battle->stateFlags & 4) || (battle->stateFlags & 0x80)) {
        result = Battle_UpdateExtraAttack((BattleView *)battle);
    } else if (battle->stateFlags & 8) {
        result = Battle_UpdateSupportAction(battle);
    } else if (battle->stateFlags & 0x10) {
        battle->stateFlags &= ~0x10;
        result = Battle_NextAction(battle);
    } else if (battle->stateFlags & 0x20) {
        result = Battle_UpdateRevive(battle);
    } else if (battle->stateFlags & 0x40) {
        result = Battle_UpdateFoeSkill10(battle);
    } else if (battle->stateFlags & 0x100) {
        result = Battle_UpdateExtraSkill(battle);
    }
    if (battle->resultFlags)
        Battle_Finish((int)battle);
    return result;
}

struct ActionDisplay {
    char pad00[0x88C];
    int active, first, second;
};

void Battle_StartAction(Battle *state)
{
    state->actionIdx = 0;
    state->extraAttacker = -1;
    for (int i = 0; i < 2; ++i) {
        state->helpKinds[i] = 0;
        state->unitFlags[i] = 0;
        BattleUnit_Show(Battle_UnitAt(state->units, i), 0, 2, 0);
    }
    state->stateFlags = 0;
    if (Battle_HasSupportAction(state)) {
        state->stateFlags |= 8;
        Battle_StartSupportAction(state);
    } else if (Battle_HasExtraSkillAt(state, state->actionIdx)) {
        state->stateFlags |= 0x100;
        Battle_StartExtraSkill((BattleView *)state);
    } else {
        state->stateFlags |= 1;
    }
    state->betweenActions = 0;
    ActionDisplay *display = (ActionDisplay *)Battle_GetHud();
    if (display) {
        display->active = 1;
        display->first = 0;
        display->second = 0;
        BattleHud_HideTurnCount((BattleHud *)display);
    }
}

void Battle_StartActions(Battle *battle)
{
    unsigned char ok[2];
    for (int i = 0; i < 2; i++) {
        ok[i] = 0;
        battle->side[i].acting = 1;
        if (!(battle->unitFlags[i] & 1) && !(battle->unitFlags[i] & 2) && !(battle->unitFlags[i] & 0x80) &&
            !(battle->unitFlags[i] & 0x200) && !(battle->unitFlags[i] & 0x400))
            ok[i] = Battle_StartUnitAction((BattleView *)battle, i, 1);
    }
    for (int i = 0; i < 2; i++) {
        if (ok[i])
            Battle_PrepareUnitHit(
                battle, i, BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]), battle->side[i].chainPos);
    }
    battle->winFlags = 0;
    battle->betweenActions = 1;
}

struct BattleHudView : BattleHud {
    void Set(int i, int v)
    {
        logSlots[i].a = v;
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }
};

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_StartExtraAttack(Battle *battle)
{
    BattleUnit *unit = At(battle->units, battle->extraAttacker);
    unit->hitCount = 0;
    unit->damageTotal = 0;
    unit->hitFlags = 0;
    int f4 = ((int)unit->foe);
    int n = ++battle->side[battle->extraAttacker].extraAttackCount;
    if (n == 1) {
        battle->stateFlags |= 4;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x12, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    } else if (n == 2) {
        battle->stateFlags |= 0x80;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x13, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    }
    BattleHud_ShowExtraAttack(((BattleHudView *)battle->hud));
    int z = 0;
    Sound_PlaySeIndex((Sound *)g_Sound, 0x22, z, 0, 0x7F, 0x40);
    BattleHudView *battleHud = ((BattleHudView *)battle->hud);
    battleHud->logLevel = 7;
    battleHud->logFrame = 0;
    battleHud->logId = 0;
    if (battle->extraAttacker == 0) {
        ((BattleHudView *)battle->hud)
            ->Set(battle->extraAttacker, (battle->side[battle->extraAttacker].chainCount - 1) % 6 + 1);
    }
    Battle_PlayExtraAttackTalk(n, battle->extraAttacker, unit, (BattleUnit *)f4);
}

struct BattleView : Battle {
    void Clear(unsigned int m) { stateFlags &= ~m; }
};

int Battle_UpdateExtraAttack(BattleView *view)
{
    int r = 0;
    BattleUnit *unit = At(((BattleView *)view)->units, ((BattleView *)view)->extraAttacker);
    if (unit && BattleUnit_IsActionDone(unit)) {
        ((BattleView *)view)->extraAttacker = -1;
        BattleHud_SetHelpText(((BattleView *)view)->hud, 0, 0);
        if (!Battle_CheckDown((BattleView *)view, 0)) {
            ((BattleView *)view)->Clear(4);
            ((BattleView *)view)->Clear(0x80);
            if (Battle_HasRevive((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x20;
                Battle_StartRevive((BattleView *)view);
            } else if (Battle_HasFoeSkill10((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x40;
                Battle_StartFoeSkill10((BattleView *)view);
            } else if (Battle_IsHouguFieldOver((BattleView *)view)) {
                ((BattleView *)view)->stateFlags |= 0x10;
                Battle_StartHouguFieldEnd((BattleView *)view);
            } else
                r = Battle_NextAction((BattleView *)view);
        }
    }
    return r;
}

int Battle_HasSupportAction(Battle *battle)
{
    int i, r = 0;
    battle->supportSide = -1;
    for (i = 0; i < 2; i++) {
        switch (battle->side[i].supportKind) {
        case 0:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].supportCategory != -1 &&
                battle->side[i].supportItem != -1)
                r = 1;
            break;
        case 1:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].supportSkill != -1)
                r = 1;
            break;
        }
    }
    return r;
}

int Battle_UpdateSupportAction(Battle *battle)
{
    int r = 0;
    int n = 0;
    int i = 0;
    BattleUnit **units = battle->units;
    for (; i < 4; i++) {
        int has = At(units, i) != 0;
        if (has) {
            BattleUnit *unit = At(units, i);
            if (unit->held == 0 && BattleUnit_IsActionDone(unit))
                n++;
            if (unit->held == -1)
                n++;
        } else
            n++;
    }
    if (n >= 4) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        BattleUnit_Show(units[0], 0, 4, 0);
        BattleUnit_Show(units[0], 1, 5, 0);
        BattleUnit_Hold(units[0], 0, 0, 0);
        BattleUnit_Hold(units[0], 0, 3, 0);
        if (!Battle_CheckDown(battle, 0)) {
            GameCamera_SetMode((GameCamera *)g_Camera, 2, 0);
            GameCamera_SetViewMode((GameCamera *)g_Camera, 1, 1);
            GameCamera_SetBattleMode((GameCamera *)g_Camera, 4);
            battle->stateFlags &= ~8;
            if (Battle_HasRevive(battle)) {
                battle->stateFlags |= 0x20;
                Battle_StartRevive(battle);
            } else if (Battle_HasSupportAction(battle)) {
                battle->stateFlags |= 8;
                Battle_StartSupportAction(battle);
            } else if (Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
                battle->stateFlags |= 0x100;
                Battle_StartExtraSkill((BattleView *)battle);
            } else {
                battle->stateFlags |= 1;
            }
        }
    }
    return r;
}

int Battle_IsHouguFieldOver(Battle *battle)
{
    int temp_v0;
    int var_a0;

    temp_v0 = BattleEffect_GetFieldSlot();
    var_a0 = 0;
    if (((temp_v0 == 1) || (temp_v0 == 2)) && (battle->houguFieldTurns <= 0)) {
        var_a0 = 1;
    }
    return var_a0 & 0xFF;
}

void Battle_EndHouguField(Battle *battle)
{
    int new_var;
    int temp_v0;
    if (battle->freezeFrames == 5) {
        temp_v0 = BattleEffect_GetFieldSlot();
        new_var = 0xF4;
        if (temp_v0 == 1) {
            *((int *)(((signed char *)(*((void **)(((signed char *)battle) + new_var)))) + 0x1144)) = 0;
        } else if (temp_v0 == 2) {
            *((int *)(((signed char *)(*(
                          (void **)(((signed char *)((void *)(((signed char *)battle) + new_var))) + 4)))) +
                      0x1144)) = 0;
            battle->timeFlags = (int)(battle->timeFlags | 0x10);
        }
        BattleEffect_SetFieldSlot(0);
        BattleEffect_SetBaseFieldSlot(0);
        BattleEffect_RestoreFieldBloom(0);
        Battle_BindFieldTint(battle);
        *((int *)(((signed char *)g_BattleFadeEffect) + 4)) = 0;
        *((int *)(((signed char *)g_BattleFadeEffect) + 0)) = 5;
        *((int *)(((signed char *)g_BattleFadeEffect) + 8)) = -1;
        *((int **)(((signed char *)g_BattleFadeEffect) + 0xC)) = (int *)0xFFFFFF;
        *((int *)(((signed char *)g_BattleFadeEffect) + 0x14)) = -1;
    }
}

int Battle_HasRevive(Battle *battle)
{
    int var_a1;

    var_a1 = 0;
    if ((battle->revived[0] != 0) || (battle->revived[1] != 0)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

int Battle_HasFoeSkill10(void *arg0)
{
    return 0;
}

struct StartFoeSkill10BattleUnitView : BattleUnit {
    void Done()
    {
        stunTurns = 0;
        BattleUnit_DeleteEffects((EventState *)this, 4);
    }

    void Clear(int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[0].flags[word] &= ~(1 << bit);
        effectTurns[0][j] = 0;
        effectAmounts[0][j] = 0;
        effectTypes[0][j] = 0;
        effectIds[0][j] = 0;
    }
};

struct StartFoeSkill10BattleHudView : BattleHud {
    void Set(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    HudSlot *At(int i)
    {
        HudSlot *s = logSlots;
        s += i;
        return s;
    }

    void Reset()
    {
        for (int i = 0; i < 2; i++) {
            if (logSlots[i].d != -1 && logSlots[i].a != -1)
                Set(i);
        }
    }
};

struct Units {
    StartFoeSkill10BattleUnitView *me, *foe, *c, *d;
};

void Battle_StartFoeSkill10(Battle *battle)
{
    g_FoeSkill10Used = 1;
    Units *units = ((Units *)battle->units);
    int id = Chara_GetSkill(units->foe->actor, 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud_SetHelpText(((StartFoeSkill10BattleHudView *)battle->hud), (int)ChaData_Text1(id), (void *)diff);
        for (int i = 0; i < 2; i++) {
            if (((StartFoeSkill10BattleHudView *)battle->hud)->At(i)->d != -1 &&
                ((StartFoeSkill10BattleHudView *)battle->hud)->At(i)->a != -1)
                ((StartFoeSkill10BattleHudView *)battle->hud)->Set(i);
        }
        BattleUnit_StartAction(units->me, 0);
        units->me->Clear(0x18);
        units->me->Clear(0x16);
        units->foe->Done();
    }
}

int Battle_UpdateFoeSkill10(Battle *battle)
{
    int result = 0;
    void **units = (void **)battle->units;
    if (BattleUnit_IsActionDone((BattleUnit *)units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        battle->stateFlags &= ~0x40u;
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= 0x20;
            Battle_StartRevive(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= 0x10;
            Battle_StartHouguFieldEnd(battle);
        } else {
            result = Battle_NextAction(battle);
        }
    }
    return result;
}

int Battle_UpdateExtraSkill(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= 0x20;
            Battle_StartRevive(battle);
        } else {
            battle->stateFlags &= ~0x100;
            battle->stateFlags |= 1;
        }
    }
    return r;
}

struct Turns {
    HudTurn v[2];

    int At(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        return v[i].id;
    }
};

struct ResolveActionBattleHudView : BattleHud {
    const HudSlot &Ge(int i) const { return logSlots[i]; }

    int Gv(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        const HudTurn &p = logTurns[i];
        return p.id;
    }

    int Gw(int i) const { return ((const Turns *)logTurns)->At(i); }

    int Gx(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : logTurns[i].id; }

    void St(int i, int s)
    {
        logTurns[i].id = s;
        logTurns[i].state = 0;
        logTurns[i].time = 0;
    }

    void Hit(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    void One(int a, int b, int c)
    {
        logLevel = a;
        logFrame = b;
        logId = c;
    }
};

inline bool Bt(unsigned int v, unsigned int b)
{
    return (v & b) != 0;
}

struct Hv {
    ResolveActionBattleHudView *v[256];
};

inline void St(Battle *battle, int i, int v)
{
    ResolveActionBattleHudView *battleHud = ((ResolveActionBattleHudView *)battle->hud);
    battleHud->logTurns[i].id = v;
    battleHud->logTurns[i].state = 0;
    battleHud->logTurns[i].time = 0;
}

inline unsigned char Lk(const BattleSide *battleSide, int i, int t)
{
    return battleSide[i].paralyzed[t];
}

inline void SetT(Battle *battle, int i, int a, int b, int c)
{
    battle->logRequests[i].kind = a;
    battle->logRequests[i].chain = b;
    battle->logRequests[i].chainIndex = c;
}

inline void Se2(int n, bool c)
{
    Sound_PlaySeIndex((Sound *)g_Sound, n, c, 0, 0x7F, 0x40);
}

inline void Se(int n)
{
    Se2(n, 1);
}

inline void Draw(Battle *battle)
{
    for (int j = 0; j < 2; j++) {
        battle->helpKinds[j] = 0xF;
        battle->unitFlags[j] |= 0x20;
        battle->unitFlags[j] |= 0x100;
    }
    GameCamera_SetMode((GameCamera *)g_Camera, 0xE, 0);
}

inline void Miss(Battle *battle)
{
    for (int j = 0; j < 2; j++) {
        battle->helpKinds[j] = 0xF;
        battle->unitFlags[j] |= 0x400;
    }
    GameCamera_SetMode((GameCamera *)g_Camera, 0xE, 0);
}

inline int L39(BattleUnitArray &l, int i)
{
    BattleUnit *unit = l.At(i);
    return unit->actionTimes;
}

inline int PI(Battle *battle, BattleUnitArray &l, int i)
{
    return Battle_GetActionTime(battle->side[i].action, (unsigned int *)L39(l, i));
}

inline void Dn(Battle *battle, bool *done, int i, int v)
{
    done[i] = 1;
    {
        ResolveActionBattleHudView *battleHud = ((Hv *)battle)->v[0xF8];
        battleHud->logTurns[i].id = v;
        battleHud->logTurns[i].state = 0;
        battleHud->logTurns[i].time = 0;
    }
    Se(0x72);
}

inline BattleUnit *Gr(BattleUnit **u, int i)
{
    return u[i];
}

inline BattleUnit *Gv(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *Gw(BattleUnitArray &l, int i)
{
    return l.u[i];
}

inline BattleUnit *Gx(BattleUnitArray *units, int i)
{
    return units->At(i);
}

void Battle_ResolveAction(Battle *battle)
{
    bool b4 = (battle->timeFlags & 4) != 0, b8 = (battle->timeFlags & 8) != 0, b10 = (battle->timeFlags & 0x10) != 0,
         b20 = (battle->timeFlags & 0x20) != 0;
    battle->timeFlags = 0;
    if (b8)
        battle->timeFlags |= 8;
    if (b10)
        battle->timeFlags |= 0x10;
    if (b20)
        battle->timeFlags |= 0x20;
    battle->extraAttacker = -1;
    int best = -1;
    if (battle->actionIdx == 0 && Gr(battle->unitArray.u, 0))
        GameCamera_StartKeyShot((GameCameraView *)g_Camera, Gr(battle->unitArray.u, 0)->kind);
    if (!b4) {
        if (battle->actionIdx == 0)
            ((ResolveActionBattleHudView *)battle->hud)->One(1, 0, 0);
        else
            ((ResolveActionBattleHudView *)battle->hud)->One(battle->actionIdx + 1, 0, 0);
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = battle->unitArray.At(i);
        if (unit) {
            BattleUnit_ClearHits(unit);
            unit->reactFlags = 0;
            unit->condFlags = 0;
        }
        battle->side[i].acting = 0;
        battle->unitFlags[i] = 0;
        battle->helpKinds[i] = 0;
    }
    bool done[2];
    unsigned char any = 0;
    for (int i = 0; i < 2; i++) {
        done[i] = 0;
        BattleUnit *unit = battle->unitArray.At(i);
        if (!unit)
            continue;
        void *c = (void *)battle->side[i].cmd[battle->actionIdx];
        if (unit->stunTurns > 0)
            Dn(battle, done, i, 2);
        else if (Bt(unit->statusMask, 2) && BattleCmd_IsAttack((int)c))
            Dn(battle, done, i, 3);
        else if ((unit->statusMask & 1) && BattleCmd_IsBreak((int)c))
            Dn(battle, done, i, 3);
        else if (Bt(unit->statusMask, 4) && BattleCmd_IsGuard((int)c))
            Dn(battle, done, i, 3);
        else if (Bt(unit->statusMask, 8) && BattleCmd_IsSkill((int)c))
            Dn(battle, done, i, 3);
        else if (Bt(unit->ailmentFlags, 8) && Lk(battle->side, i, battle->actionIdx))
            Dn(battle, done, i, 4);
        if (done[i]) {
            any = 1;
            BattleUnit_StartAction(unit, 0);
            if (i == 0 && (battle->winFlags & 1)) {
                Battle_SetChain(battle, 0);
                battle->winFlags &= ~1;
            } else if (i == 1 && (battle->winFlags & 2)) {
                Battle_SetChain(battle, 0);
                battle->winFlags &= ~2;
            }
            if (((ResolveActionBattleHudView *)battle->hud)->Ge(i).d != -1 &&
                ((ResolveActionBattleHudView *)battle->hud)->Ge(i).a != -1)
                ((ResolveActionBattleHudView *)battle->hud)->Hit(i);
        }
    }
    if (any) {
        if (done[0] && done[1]) {
            best = 2;
            battle->unitFlags[0] |= 2;
            battle->unitFlags[1] |= 2;
        } else
            for (int i = 0; i < 2; i++) {
                int o = i == 0;
                if (!done[i]) {
                    int id;
                    if (i == 0 && (battle->winFlags & 1)) {
                        Battle_SelectUnitAction(battle, 0, 0, 0);
                        best = 0;
                        id = battle->side[i].action;
                    } else if (i == 1 && (battle->winFlags & 2)) {
                        Battle_SelectUnitAction(battle, 1, 0, 0);
                        best = 1;
                        id = battle->side[i].action;
                    } else {
                        void *cs[2];
                        cs[i] = (void *)battle->side[i].cmd[battle->actionIdx];
                        cs[o] = 0;
                        unsigned char t = 0;
                        int r = Battle_JudgeSkills(battle, (int *)cs, battle->actionIdx - 1, &t);
                        if (r == -1)
                            r = Battle_JudgeCmds(battle, (int *)cs);
                        if (r != -1) {
                            Battle_SelectUnitAction(battle, i, 0, 1);
                            best = r;
                            id = battle->side[i].action;
                        } else {
                            best = -1;
                            Miss(battle);
                            id = battle->side[i].action;
                        }
                    }
                    if (id == 8) {
                        battle->unitFlags[o] |= 0x400;
                        Draw(battle);
                    }
                }
            }
    } else if ((battle->winFlags & 1) || (battle->winFlags & 2)) {
        int w = 1;
        if (battle->winFlags & 1)
            w = 0;
        {
            int z = 0;
            Battle_SelectUnitAction(battle, w, z, 0);
        }
        best = w != 0;
    } else {
        unsigned char q = 0;
        if ((battle->winFlags & 4) || (battle->winFlags & 8))
            q = 1;
        else
            Battle_SetChain(battle, 0);
        int ids[2];
        ids[1] = ids[0] = -1;
        unsigned char ok = 1;
        for (int i = 0; i < 2; i++) {
            int r = Battle_GetChain(battle);
            BattleUnit *unit = battle->unitArray.At(i);
            if (q) {
                battle->chain = 0;
                r = battle->chain;
                int x = -1;
                if (unit)
                    x = unit->state;
                if (x != 4 && x != 0xC && x != 0xD)
                    r = 1;
            }
            ids[i] = battle->side[i].action =
                Battle_GetUnitActionForCmd(battle, i, (int)((void *)battle->side[i].cmd[battle->actionIdx]), r);
            if (!Battle_IsUnitUp(battle, i, battle->actionIdx)) {
                battle->unitFlags[i] |= 2;
                if (ok)
                    ok = 0;
            }
        }
        int r = battle->judgeResult;
        if (ok) {
            if (r == -1) {
                void *cs[2];
                cs[0] = (void *)battle->side[0].cmd[battle->actionIdx];
                cs[1] = (void *)battle->side[1].cmd[battle->actionIdx];
                unsigned char t = 0;
                r = Battle_JudgeSkills(battle, (int *)cs, battle->actionIdx - 1, &t);
                if (r == -1)
                    r = Battle_JudgeCmds(battle, (int *)cs);
            }
        } else
            r = (battle->unitFlags[0] & 2) != 0;
        int same = 0;
        best = r;
        if (r == -1)
            Miss(battle);
        else if (r == 2) {
            if (ids[0] == 8 && ids[1] == 8) {
                for (int j = 0; j < 2; j++) {
                    battle->helpKinds[j] = 0xF;
                    battle->unitFlags[j] |= 0x20;
                }
                GameCamera_SetMode((GameCamera *)g_Camera, 0xE, 0);
                BattleHud_ShowEven(((ResolveActionBattleHudView *)battle->hud));
            }
            if (ids[0] == 8 || ids[1] == 8) {
                for (int j = 0; j < 2; j++)
                    battle->unitFlags[j] |= 8;
            } else {
                Rng g;
                int p = g.Next() % 100 + 1;
                int th = 0x32;
                if (BattleAction_IsBreak(ids[0]) && BattleAction_IsBreak(ids[1]))
                    th = 0x14;
                else if (BattleAction_IsGuard(ids[0]) && BattleAction_IsGuard(ids[1]))
                    th = 0x21;
                if (th >= p)
                    same = 1;
                for (int i = 0; i < 2; i++) {
                    int o = i == 0;
                    int a = PI(battle, battle->unitArray, i), b = PI(battle, battle->unitArray, o);
                    if (b < a)
                        battle->helpKinds[o] = a - b;
                    if (same)
                        battle->unitFlags[i] |= 8;
                    else {
                        {
                            BattleUnit *unit = battle->unitArray.At(i);
                            unit->condFlags |= 0x10;
                        }
                        battle->unitFlags[i] |= 0x10;
                    }
                }
            }
        } else if (r == 3) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 0));
            BattleUnit_Update(Gr(battle->unitArray.u, 0));
            if (ids[1] == 8)
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 8);
            else {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= 0x80;
            }
        } else if (r == 5) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 0));
            BattleUnit_Update(Gr(battle->unitArray.u, 0));
            if (ids[1] != 8) {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= 2;
                battle->unitFlags[1] |= 4;
            }
        } else if (r == 4) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 1));
            BattleUnit_Update(Gr(battle->unitArray.u, 1));
            if (ids[0] == 8)
                BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 8);
            else {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
                battle->unitFlags[0] |= 0x80;
            }
        } else if (r == 6) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 1));
            BattleUnit_Update(Gr(battle->unitArray.u, 1));
            if (ids[0] != 8) {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
                battle->unitFlags[0] |= 2;
                battle->unitFlags[0] |= 4;
            }
        } else if (r == 7) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] =
                Battle_GetActionTime(battle->side[1].action, (unsigned int *)(Gr(battle->unitArray.u, 1)->actionTimes));
        } else if (r == 8) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] =
                Battle_GetActionTime(battle->side[0].action, (unsigned int *)(Gr(battle->unitArray.u, 0)->actionTimes));
        } else if (r == 9) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 10) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] = 0x270F;
        } else if (r == 11) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 12) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] = 0x270F;
        } else
            for (int i = 0; i < 2; i++) {
                if (battle->unitFlags[i] & 2)
                    continue;
                if (BattleAction_IsSkill(ids[i])) {
                    battle->unitFlags[i] |= 2;
                    continue;
                }
                if (ids[i] == 0x1F || ids[i] == 0x20) {
                    battle->unitFlags[i] |= 2;
                    continue;
                }
                int o = i == 0;
                if (ok) {
                    if (ids[i] == 8 || ids[o] == 8) {
                        if (ids[i] == 8 && i == r) {
                            if ((battle->unitFlags[o] & 2) || ids[o] == -1 || BattleAction_IsSkill(ids[o]) ||
                                ids[o] == 0x1F || ids[o] == 0x20)
                                Draw(battle);
                            else {
                                battle->unitFlags[i] |= 0x20;
                                battle->helpKinds[i] = PI(battle, battle->unitArray, o) + 9;
                            }
                        } else if (ids[o] == 8 && i != r) {
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= 0x10;
                            }
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= 0x80;
                            }
                        }
                    } else if (r == 0 || r == 1) {
                        if (i != r) {
                            int a = PI(battle, battle->unitArray, i), b = PI(battle, battle->unitArray, o);
                            int x = 0;
                            if (b >= a)
                                x = (int)((b + b - a) * 0.5f);
                            battle->helpKinds[i] = x;
                        }
                    }
                } else if (ids[i] == -1 || ids[o] == -1) {
                    if (ids[i] == 8 && ids[o] == -1)
                        Draw(battle);
                    else if (ids[i] == -1) {
                        battle->unitFlags[i] |= 2;
                        battle->unitFlags[i] |= 4;
                    }
                }
                int w = 0;
                if (i == r)
                    w = 1;
                if (w) {
                    BattleUnit *unit = battle->unitArray.At(i);
                    unit->condFlags |= 0x10;
                }
            }
        if (q)
            Battle_SetChain(battle, 0);
    }
    battle->stateFlags &= ~1;
    int hit = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        if (best == i && !(battle->unitFlags[i] & 0x100)) {
            int n = battle->side[i].chainCount % 6 + 1;
            battle->side[i].chainPos = n;
            int k = n - 1;
            if (n == 1) {
                SetT(battle, i, 1, n, -1);
                hit = 1;
                if (((ResolveActionBattleHudView *)battle->hud)->Ge(o).d != -1 &&
                    ((ResolveActionBattleHudView *)battle->hud)->Ge(o).a != -1)
                    SetT(battle, o, 3, -1, -1);
            } else if (n >= 2) {
                battle->logRequests[i].kind = 2;
                battle->logRequests[i].chain = n;
                hit = 1;
                battle->logRequests[i].chainIndex = k;
            }
            battle->side[i].skillUsed[battle->actionIdx] = 1;
            battle->side[i].chainCount++;
        } else {
            bool w = 0;
            if (best == i)
                if (battle->unitFlags[i] & 0x100)
                    w = 1;
            battle->side[i].skillUsed[battle->actionIdx] = w;
            battle->side[i].chainPos = 0;
            battle->side[i].chainCount = 0;
        }
        if (((Hv *)battle)->v[0xF8]->Gw(i) == -1) {
            if ((battle->unitFlags[i] & 2) &&
                BattleCmd_IsSkill((int)((void *)battle->side[i].cmd[battle->actionIdx]))) {
                St(battle, i, 0);
                Se(0x72);
            }
            if (!battle->side[i].cmd[battle->actionIdx])
                St(battle, i, 1);
        }
    }
    if (!hit)
        for (int i = 0; i < 2; i++) {
            if (((ResolveActionBattleHudView *)battle->hud)->Ge(i).d != -1 &&
                ((ResolveActionBattleHudView *)battle->hud)->Ge(i).a != -1) {
                if ((battle->side[0].action == 8 && battle->side[1].action != 0) || (best >= 3 && best < 7))
                    ((ResolveActionBattleHudView *)battle->hud)->Hit(i);
                else
                    SetT(battle, i, 3, -1, -1);
            }
        }
    if (best == 0) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (best == 1) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~1;
    } else if (best == 2) {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
        battle->perfectFlags &= ~1;
    } else if (best == 3) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (best == 4) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (best == 5) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (best == 6) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~1;
    } else {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
    }
    battle->actions[battle->actionIdx] = best;
    battle->stateFlags |= 2;
    Battle_StartActions(battle);
    battle->judgeResult = -1;
}

struct Ar {
    int v[11];

    int At(int i) const { return v[i]; }
};

inline void Kill(BattleUnit *unit)
{
    List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
    List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
    List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
    List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
    List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
    List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
}

inline bool SetPos(int v)
{
    return v > 0;
}

int Battle_UpdateUnitActions(Battle *battle)
{
    int res = 0;
    bool b5 = 0;
    bool b4 = 0;
    for (int i = 0; i < 2; i++) {
        int fl = battle->unitFlags[i];
        if (fl & 4)
            continue;
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        BattleUnit *foe = unit->foe;
        if (unit->stunTurns > 0) {
            battle->unitFlags[i] = fl | 4;
            continue;
        }
        if (battle->helpKinds[i])
            battle->helpKinds[i]--;
        if (fl & 0x400) {
            if (battle->helpKinds[i] <= 0) {
                battle->unitFlags[i] = fl & ~0x400;
                battle->unitFlags[i] |= 4;
            }
        } else if (fl & 0x200) {
            if (battle->helpKinds[i] < 2) {
                if (((Ar *)battle->actions)->At(battle->actionIdx) == 0xB ||
                    ((Ar *)battle->actions)->At(battle->actionIdx) == 0xC) {
                    Battle_StartUnitAction((BattleView *)battle, i, 0);
                    battle->unitFlags[i] &= ~0x200;
                    unit->condFlags |= 0x10;
                    BattleUnit_UpdateScript(unit);
                    battle->unitFlags[i] |= 1;
                } else {
                    BattleUnit_ClearEvents(foe, 0);
                    Battle_StartUnitAction((BattleView *)battle, i, 0);
                    battle->unitFlags[i] &= ~0x200;
                    unit->condFlags |= 0x10;
                    BattleUnit_UpdateScript(unit);
                    battle->unitFlags[i] |= 1;
                }
            }
        } else if (fl & 0x40) {
            if (battle->helpKinds[i] <= 0) {
                battle->unitFlags[i] = fl & ~0x40;
                battle->unitFlags[i] |= 4;
                b5 = 1;
            }
        } else if (fl & 0x80) {
            if (BattleUnit_IsActionDone(foe)) {
                BattleHud_SetHelpText(battle->hud, 0, 0);
                if (!Battle_CheckDown(battle, 1)) {
                    battle->unitFlags[i] &= ~0x80;
                    BattleUnit *unit = Battle_UnitAt(battle->units, i);
                    unit->condFlags |= 0x10;
                    if (Battle_StartUnitAction((BattleView *)battle, i, 0)) {
                        int v = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
                        battle->side[i].skillUsed[battle->actionIdx] = 1;
                        battle->side[i].chainCount++;
                        battle->side[i].chainPos++;
                        Battle_PrepareUnitHit(battle, i, v, battle->side[i].chainPos);
                        battle->logRequests[i].kind = 1;
                        battle->logRequests[i].chain = 1;
                        battle->logRequests[i].chainIndex = -1;
                    } else
                        battle->side[i].skillUsed[battle->actionIdx] = 1;
                } else
                    b4 = true;
            }
        } else if (unit->reactFlags & 1)
            battle->unitFlags[i] = fl | 4;
        else if (fl & 0x20) {
            bool k = 0;
            if (!(fl & 8))
                if (!(fl & 0x100))
                    if (battle->helpKinds[i] == 8) {
                        k = 1;
                        BattleUnit_ShowDamageNumber(foe, 0xC, 0, 0, 0);
                        Kill(foe);
                        foe->condFlags &= ~0x10;
                    }
            if (battle->helpKinds[i] <= 0) {
                if (!(battle->unitFlags[i] & 8)) {
                    if (battle->unitFlags[i] & 0x100)
                        battle->unitFlags[i] |= 1;
                    else if (!Battle_CheckDown(battle, 1)) {
                        int a = 9;
                        switch ((battle->side[i].chainPos - 1) % 3) {
                        case 0:
                            a = 9;
                            break;
                        case 1:
                            a = 0xA;
                            break;
                        case 2:
                            a = 0xB;
                            break;
                        }
                        Battle_SetUnitAction(battle, i, a, 1, 1, 1);
                        Battle_PrepareUnitHit(battle, i, 1, battle->side[i].chainPos);
                    } else
                        b4 = true;
                }
                battle->unitFlags[i] &= ~0x20;
            }
            if (k)
                BattleUnit_ReactToHit(unit);
        } else {
            int e2;
            int e1 = fl & 1;
            if (!e1 && (e2 = fl & 2, !e2) && battle->helpKinds[i] <= 0) {
                if (Battle_StartUnitAction((BattleView *)battle, i, 0)) {
                    int v = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
                    Battle_PrepareUnitHit(battle, i, v, battle->side[i].chainPos);
                }
            } else if ((fl & 2) || (fl & 1)) {
                if (BattleUnit_IsActionDone(unit))
                    battle->unitFlags[i] |= 4;
            }
        }
    }
    int n = 0;
    BattleUnit *unit;
    if (!(battle->endFlags & 1) && !(battle->endFlags & 2))
        for (int i = 0; i < 2; i++)
            if ((battle->unitFlags[i] & 4) && !BattleUnit_IsTurning(Battle_UnitAt(battle->units, i)) &&
                (unit = Battle_UnitAt(battle->units, i), !SetPos(unit->f128)))
                n++;
    int go = 0;
    if (n >= 2 || b4 || battle->winFlags)
        go = 1;
    if (go) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        if (b5)
            GameCamera_StartKeyShot((GameCameraView *)g_Camera, Battle_UnitAt(battle->units, 0)->kind);
        if (!Battle_CheckDown(battle, 0)) {
            battle->stateFlags &= ~2;
            battle->extraAttacker = -1;
            for (int j = 0; j < 2; j++)
                if (Battle_IsThirdInChain((int)battle, j)) {
                    battle->extraAttacker = j;
                    break;
                }
            int k = BattleEffect_GetFieldSlot();
            if (battle->actionIdx + 1 >= 6 && (k == 1 || k == 2))
                battle->houguFieldTurns--;
            if (Battle_HasRevive(battle)) {
                battle->stateFlags |= 0x20;
                Battle_StartRevive(battle);
            } else if (battle->extraAttacker != -1)
                Battle_StartExtraAttack(battle);
            else if (Battle_HasFoeSkill10(battle)) {
                battle->stateFlags |= 0x40;
                Battle_StartFoeSkill10(battle);
            } else if (Battle_IsHouguFieldOver(battle)) {
                battle->stateFlags |= 0x10;
                Battle_StartHouguFieldEnd(battle);
            } else
                res = Battle_NextAction(battle);
        }
    }
    return res;
}

inline int Cc(BattleHud *battleHud, int i)
{
    HudSlot *hudSlot = battleHud->logSlots;
    return hudSlot[i].d;
}

inline int C0(BattleHud *battleHud, int i)
{
    HudSlot *hudSlot = battleHud->logSlots;
    return hudSlot[i].a;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

int Battle_NextAction(Battle *battle)
{
    int res = 0;
    battle->actionIdx++;
    battle->actionCount++;
    int next = 0;
    if (battle->actionIdx >= 6) {
        res = next = 1;
        battle->turn++;
        g_FoeSkill10Used = 0;
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = At(battle->units, i);
        if (unit) {
            BattleUnit_TickEffects(unit, 0);
            if (next)
                BattleUnit_EndTurn(unit);
            unit->hitCount = 0;
            unit->damageTotal = 0;
            unit->hitFlags = 0;
            battle->side[i].startHp = Chara_GetHp(unit->actor);
        } else
            battle->side[i].startHp = 0;
        BattleHud *battleHud = Battle_GetHud();
        if (battleHud) {
            if (next) {
                battleHud->logSlots[i].b = -1;
                battleHud->logSlots[i].a = -1;
                battleHud->logSlots[i].c = 0;
                battleHud->logSlots[i].d = -1;
                battleHud->logSlots[i].e = 0;
                Layout_SetFlags(&battleHud->helpLayout, g_LayoutHidden);
            } else
                battleHud->logSlots[i].e = 0;
        }
    }
    if (Battle_CheckDown(battle, 0))
        battle->resultFlags |= 1;
    if (next && battle->turnLimit > 0 && battle->turn >= battle->turnLimit) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            battle->resultFlags |= 2;
        else {
            battle->resultFlags |= 2;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    battle->stateFlags = 0;
    if (!next && Battle_HasSupportAction(battle)) {
        battle->stateFlags |= 8;
        Battle_StartSupportAction(battle);
    } else if (!next && Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
        battle->stateFlags |= 0x100;
        Battle_StartExtraSkill((BattleView *)battle);
    } else
        battle->stateFlags |= 1;
    battle->betweenActions = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            BattleHud *battleHud = battle->hud;
            if (Cc((BattleHud *)battle->hud, i) != -1 && C0((BattleHud *)battle->hud, i) != -1) {
                battleHud->logSlots[i].b = -1;
                battleHud->logSlots[i].c = 0;
                battleHud->logSlots[i].d = 2;
            }
            for (int j = 0; j < 6; j++) {
                battle->side[i].lastCmds[j] = battle->side[i].cmd[j];
                battle->side[i].prevSkillUsed[j] = battle->side[i].skillUsed[j];
            }
        }
    }
    return res;
}

struct BattleActionInput {
    int type;
    int first;
    int second;
    int third;
};

struct BattleActionRequest {
    unsigned char mode;
    BattleActionInput input;
    int arg14;
    int arg18;
    int arg1C;
    unsigned char flags;
    int arg24;
    int arg28;
    int arg2C;
    int arg30;
    int arg34;
    int arg38;
    float duration;
    int arg40;
    BattleActionRequest();
};

inline BattleActionRequest::BattleActionRequest()
{
    mode = 0;
    arg18 = 0;
    arg14 = 0;
    arg1C = 0;
    flags = 0;
    arg40 = 0;
    arg38 = 0;
    arg34 = 0;
    arg30 = 0;
    arg2C = 0;
    arg28 = 0;
    arg24 = 0;
    duration = 0.0f;
}

void Battle_StartSupport(Battle *battle, int index, BattleActionInput input)
{
    BattleActionRequest request;
    request.input = input;
    BattleUnit_StartSupport(Battle_UnitAt(battle->units, index), request);
    BattleUnit_UpdateScript(Battle_UnitAt(battle->units, index));
}

void Battle_RunSkillHits(Battle *battle)
{
    int i = 0;
    int valid = 1;
    BattleUnit **units = battle->units;
    do {
        BattleUnit *unit = (i < 0 || !valid) ? 0 : units[i];
        if (unit && BattleUnit_TakeSkillHit(unit))
            Battle_ApplySkillHit(battle, unit);
        ++i;
        valid = i < 4;
    } while (valid);
}

struct R {
    int frame;
    BattleUnit *source;
    int sound, bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char applies, mode;

    R(const R &o)
        : frame(o.frame), source(o.source), sound(o.sound), bone(o.bone), effect(o.effect), addsEffect(o.addsEffect),
          action(o.action), v(o.v), applies(o.applies), mode(o.mode)
    {
    }

    R() {}
};

struct A {
    unsigned char preview;
    int skill, crit, hp, mp, reduction;
    float magicAttackMod, magicDefenseMod, attackMod, defenseMod, critMod, targetCritMod, multiplier;
    int damageCut, startHp;
};

struct Bb {
    unsigned char preview;
    int v[16];
};

struct BattleUnitView : BattleUnit {
    void Rd(R *a) const
    {
        a->frame = skillHitFrame;
        a->source = (BattleUnit *)skillHitSource;
        a->sound = skillHitSound;
        a->bone = skillHitBone;
        a->effect = skillHitEffect;
        a->addsEffect = skillHitAddsEffect;
        a->action = skillHitAction;
        a->v.x = skillHitPosition.x;
        a->v.y = skillHitPosition.y;
        a->v.z = skillHitPosition.z;
        a->applies = skillHitApplies;
        a->mode = skillHitMode;
    }
};

struct Rq {
    A a;
    Bb b;

    Rq() {}

    Rq(A x, Bb y) : a(x), b(y) {}
};

extern "C" {
void BattleUnit_ApplySkill(BattleUnit *, BattleUnit *, R, A *);
void BattleUnit_ApplySupport(BattleUnit *, BattleUnit *, R, Bb *);
}

inline bool Has(BattleUnit **u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *unit)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt((const int (*)[3])unit->effects, i, 0x18))
            n++;
    return n > 0;
}

void Battle_ApplySkillHit(Battle *battle, BattleUnit *battleUnit)
{
    BattleUnitView *view = (BattleUnitView *)battleUnit;
    R r;
    view->Rd(&r);
    BattleUnit *unit = r.source;
    int id = unit->skill;
    Rq rq;
    rq.a = (*(A *)&unit->params);
    rq.b = (*(Bb *)&unit->supportPreview);
    int kind = -1, sub = -1;
    int mode = unit->pending;
    switch (mode) {
    case 1:
        kind = SkillData_Get0A(id);
        sub = SkillData_Get0C(id);
        break;
    case 2:
        Action_GetTargets(&rq.b.v[0], &kind, &sub);
        break;
    }
    BattleUnit *t = 0;
    switch (kind) {
    case 0:
        t = unit;
        break;
    case 1:
        t = unit->foe;
        break;
    case 2:
        t = unit;
        break;
    }
    if (!t)
        return;
    for (int i = 0; i < 4; i++) {
        if (!Has(battle->units, i))
            continue;
        BattleUnit *g = 0;
        bool done = false;
        if (sub == 0) {
            g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 0);
            if (kind == 2 && i == 0)
                t = unit->foe;
            else
                done = true;
        } else if (sub == 1) {
            g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 1);
            if (kind == 2 && i == 0)
                t = unit->foe;
            else
                done = true;
        } else if (sub == 2) {
            if (i == 0 || i == 2)
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 1 || i == 3) {
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 1);
                if (kind == 2 && i == 1)
                    t = unit->foe;
                else
                    done = true;
            }
        } else {
            if (i == 0)
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 1) {
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 1);
                t = unit->foe;
            } else if (i == 2)
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 3) {
                g = (BattleUnit *)BattleUnit_GetMasterOrServant(t, 1);
                done = true;
            }
        }
        if (g) {
            if (Any(g)) {
                rq.b.preview = 1;
                rq.a.preview = 1;
            }
            if (mode == 1)
                BattleUnit_ApplySkill(unit, g, r, &rq.a);
            else {
                R x, y;
                R *px = &x, *py = &y;
                BattleUnit_ApplySupport(unit, g, r, &rq.b);
            }
        }
        if (done)
            break;
    }
}

bool Battle_IsSkillClashFor(int actor, int side)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return false;
    }

    int action = Battle_CurAction(battle);
    if (side == 0) {
        if (action == 9 || action == 10) {
            if ((action == 9 && actor == 0) || (action == 10 && actor == 1)) {
                return true;
            }
        }
    } else if (side == 1) {
        if (action == 11 || action == 12) {
            if ((action == 11 && actor == 0) || (action == 12 && actor == 1)) {
                return true;
            }
        }
    }
    return false;
}

int Battle_IsExtraAttackFor(int who)
{
    Battle *battle = Battle_Get();
    if (battle) {
        int *act = battle->actions;
        int a = act[battle->actionIdx];
        if (a == 7 || a == 8) {
            if ((a == 7 && who == 0) || (a == 8 && who == 1))
                return 1;
        }
    }
    return 0;
}

inline int CanUse(BattleUnit *unit)
{
    int ok = 0;
    if (Chara_GetKind(unit->actor) == 1 && !func_08821E40(unit->kind))
        ok = UnitPattern_CheckConds(unit, unit->houguCond1, unit->houguJoin1, unit->houguCond2, unit->houguJoin2,
            unit->houguCond3, unit->houguValue1, unit->houguValue2, unit->houguValue3);
    return ok & 0xFF;
}

inline int Check(Battle *battle, int i)
{
    unsigned char r = 0;
    BattleUnit *unit = At(battle->units, i);
    if (CanUse(unit) && Battle_GetInfoRank(battle, i, 4, 1) >= 3)
        r = 1;
    return r & 0xFF;
}

inline int Ck(Battle *battle, int i)
{
    int z = 0;
    if (battle->flags & 0x40) {
    } else {
        int r;
        if (i == 0)
            r = Battle_CanUseHougu(i);
        else
            r = Check(battle, i);
        z = r;
    }
    return z;
}

int Battle_CanUnitUseHougu(int index)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return Ck(battle, index);
}

int Battle_IsHouguForeseen(void)
{
    Battle *battle = Battle_Get();
    int r;
    if (!battle || (battle->flags & 0x40))
        return 0;
    r = 0;
    if (Battle_GetInfoRank(battle, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1))
        r = 1;
    return r;
}

typedef struct BUnit {
    char p[0x18];
    int kind;
} BUnit;

typedef struct BSide {
    int f0;
    BUnit *u;
} BSide;

int Battle_IsHouguComing(void)
{
    Battle *battle = Battle_Get();
    int r;
    BSide *bSide;
    if (!battle || (battle->flags & 0x40))
        return 0;
    bSide = ((BSide *)battle->units);
    r = 0;
    if (bSide->u->kind == 0x27 && battle->turn == 9)
        r = 1;
    else if (Battle_GetInfoRank(battle, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1))
        r = 1;
    else if (Battle_HasHouguCmd(1, 0))
        r = 1;
    return r;
}

int Battle_GetActionIdx(void)
{
    Battle *result = Battle_Get();
    if (result != 0) {
        return result->actionIdx;
    }
    return -1;
}

int Battle_IsPlayerHouguDone(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (units[0]->state == 0x1F)
        g_PlayerHouguStarted = 1;
    if (g_PlayerHouguStarted && BattleUnit_IsActionDone(units[0]))
        r = 1;
    return r;
}

struct P {
    int f0;
};

struct Sub {
    struct P *p;
};

struct O {
    char p[0x54];
    int flags;
    char q[0xF4 - 0x58];
    struct Sub units;
};

unsigned char Battle_PlayerCanUseHougu(void *oArg)
{
    O *o = (O *)oArg;
    int r;
    g_PlayerHouguStarted = 0;
    r = 0;
    if (o->flags & 0x2000) {
        struct Sub *units = &o->units;
        if (Chara_GetSkill((Actor *)units->p->f0, 10, 1, 0) != -1)
            r = 1;
    }
    return r;
}

int Battle_UpdateFoeAction(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1])) {
        r = 1;
        Battle_Finish((int)battle);
        battle->outcome = 1;
    }
    return r;
}

struct MovingUnit {
    char pad00[0x30];
    UnitPosition position;
    char pad40[0xF0];
    float speed;
    int frames;
};

struct Random {
    unsigned state;

    Random() : state(rand()) {}

    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

void Battle_StartApproach(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit_Show(units[0], 0, 3, 0);
    BattleUnit_Show(units[0], 1, 2, 0);
    MovingUnit *first = (MovingUnit *)units[0];
    UnitPosition position(first->position);
    g_BattleBasePositions[0] = position;
    first = (MovingUnit *)units[0];
    first->speed = 8.0f;
    first->frames = 10;
    BattleUnit_Show(units[1], 0, 0, 0);
    BattleUnit_Show(units[1], 0, 2, 0);
    if (!BattleUnit_IsServant(units[0]))
        return;
    BattleUnit *selected = 0;
    if (BattleUnit_IsServant(units[1])) {
        Random random;
        if (random.Next() % 3 == 0) {
            if (Chara_GetHpPercent(units[1]->actor) >= 30.0f)
                selected = units[1];
            else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f)
                selected = units[0];
        } else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f) {
            selected = units[0];
        }
    } else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f) {
        selected = units[0];
    }
    if (selected)
        BattleUnit_PlayVoice(selected, 19, 0);
}

void Battle_FinishApproach(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit_SetState((BattleUnitView *)units[0], 0, 0);
    BattleUnit_SetState((BattleUnitView *)units[1], 0, 0);
    Vec3W *pos = (Vec3W *)g_BattleBasePositions;
    (*(Vec3W *)&units[0]->position) = pos[0];
    (*(Vec3W *)&units[1]->position) = pos[1];
    BattleUnit_Show(units[0], 1, 0, 0);
    BattleUnit_Show(units[0], 1, 3, 0);
}

void Battle_StartReturn(Battle *battle)
{
    GameCamera_SetMode((GameCamera *)g_Camera, 5, 0);
    g_BattleReturnFrames = 0;
    int index = 0;
    float speed = 4.0f;
    BattleUnit **units = battle->units;
    const int duration = 10;
    unsigned int cursor = (unsigned int)battle;
    do {
        BattleUnit *unit = index < 0 || index >= 4 ? 0 : *units;
        int *words = (int *)cursor;
        words[0x338 / sizeof(int)] = 0;
        if (!words[0x338 / sizeof(int)]) {
            BattleUnit_StartAction(unit, 2);
            *(float *)((char *)unit + 0x130) = speed;
            *(int *)((char *)unit + 0x134) = duration;
        }
        ++index;
        ++units;
        cursor += 4;
    } while (index < 2);
}

struct TimerView {
    char pad[0x338];
    int timer;
};

int Battle_UpdateReturn(Battle *battle)
{
    int i = 0;
    BattleUnit **units = battle->units;
    unsigned int cursor = (unsigned int)battle;
    do {
        int timer = ((TimerView *)cursor)->timer;
        if (timer > 0) {
            timer--;
            ((TimerView *)cursor)->timer = timer;
            if (timer == 0)
                BattleUnit_StartAction(Battle_UnitAt(units, i), 2);
        }
        cursor += 4;
        ++i;
    } while (i < 2);
    return ++g_BattleReturnFrames >= 10;
}

void Battle_StartPlayerHougu(signed char *battle)
{
    Var_AddClamp(VAR_HOUGU_USED, 1, 0, 0x98967F);
    Battle_StartSkill((Battle *)battle, 0, Chara_GetSkill((Actor *)(*(*(int **)((char *)battle + 0xF4))), 0xA, 1, 0));
}

struct StartFoeHouguBattleHudView : BattleHud {
    void Show(bool on, int kind, int part);

    bool Neg() const { return helpFrame < 0; }
};

inline void StartFoeHouguBattleHudView::Show(bool on, int kind, int part)
{
    HudHelp_Set((HudHelp *)&helpFrame, on, kind, part);
}

inline void Bar(StartFoeHouguBattleHudView *battleHud, bool k, int i, int p)
{
    HudHelp_Set((HudHelp *)&battleHud->helpFrame, k, i, p);
}

inline void Bar(StartFoeHouguBattleHudView *battleHud, int i, int p)
{
    HudHelp_Set((HudHelp *)&battleHud->helpFrame, 1, i, p);
}

void Battle_StartFoeHougu(Battle *battle)
{
    BattleUnit **units = battle->units;
    int id = Chara_GetSkill(units[1]->actor, 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        int diff = 0 != strcmp(ChaData_Text0(id), ChaData_Text1(id));
        BattleHud_SetHelpText(((StartFoeHouguBattleHudView *)battle->hud), (int)ChaData_Text1(id), (void *)diff);
    }
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *unit = units[0];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects((EventState *)unit, 4);
    unit = units[1];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects((EventState *)unit, 4);
    StartFoeHouguBattleHudView *hud = ((StartFoeHouguBattleHudView *)battle->hud);
    if (hud && hud->helpFrame < 0) {
        int kind = battle->skillSide;
        bool on = 1;
        HudHelp_Set((HudHelp *)&hud->helpFrame, on, kind, 0x1F400C9);
        if (kind == 0) {
            Layout_ShowPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2, 1);
            Layout_ShowPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2, 0);
            Layout_SetPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2,
                ((StartFoeHouguBattleHudView *)battle->hud)->helpPart);
        } else if (kind == 1) {
            Layout_ShowPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2, 1);
            Layout_ShowPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_pc_2, 0);
            Layout_SetPartNamed(&((StartFoeHouguBattleHudView *)battle->hud)->helpLayout, s_skl_name_enm_2,
                ((StartFoeHouguBattleHudView *)battle->hud)->helpPart);
        }
    }
}

int Battle_HasExtraSkillAt(Battle *battle, int n)
{
    int k = Battle_UnitAt(battle->units, 1)->kind;
    int r = 0;
    if (n > 0 && k == 0x29) {
        BattleUnit *unit = Battle_UnitAt(battle->units, 0);
        if (unit && (unsigned char)((unit->ailmentFlags & 0x40) != 0) && (battle->extraSkillFlags & (1 << n)))
            r = 1;
    }
    return r;
}

void Battle_RollExtraSkills(Battle *battle, int threshold)
{
    battle->extraSkillFlags = 0;
    Rng random;
    int i = 0;
    do {
        int roll = random.Next() % 100;
        if (i && roll <= threshold)
            battle->extraSkillFlags |= 1 << i;
        ++i;
    } while (i < 6);
}

void Battle_ClearExtraSkillAt(Battle *battle, int p1)
{
    battle->extraSkillFlags = (battle->extraSkillFlags & (~(1 << p1)));
}

struct SetUnitActionBattleUnitView : BattleUnit {
    bool Down() const { return (condFlags & 0x80) != 0; }
};

int Battle_SetUnitAction(Battle *battle, int i, int kind, bool effect, bool now, bool mark)
{
    bool ok = true;
    SetUnitActionBattleUnitView *unit = (SetUnitActionBattleUnitView *)Battle_UnitAt(battle->units, i);
    int r = 0;
    if (BattleState_IsSameLoop(unit->state, kind))
        ok = false;
    if (ok) {
        BattleUnit_StartAction(unit, kind);
        BattleUnit_UpdateScript(unit);
    }
    if (mark)
        battle->unitFlags[i] |= 1;
    if (effect) {
        if (now)
            r = 1;
        else if (!(battle->unitFlags[i] & 8))
            List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    }
    if (kind == 8)
        unit->reactFlags |= 2;
    if ((battle->unitFlags[i] & 8) || (battle->unitFlags[i] & 0x10) || unit->Down()) {
        List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
        List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
        List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
        List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
        List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
        List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
        List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
        List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
        List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
        List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
        List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
        List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
        List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
        List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
        List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
        List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
        List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
        List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
        if (!unit->Down())
            List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    }
    return r;
}

struct Side2 {
    int cmd[6];
    char p[0xA4];
    int action;
    char q[0x10];
    int chainCount;
    char r[0x38];

    int Cmd(int i)
    {
        int *c = cmd;
        return c[i];
    }
};

struct Bat {
    char p[0x104];
    Side2 side[2];
};

struct Unit2 {
    char p[0x1140];
    unsigned int flags;
};

void Battle_SelectUnitAction(Battle *battle, int i, unsigned char c, unsigned char d)
{
    int o = 0;
    int turn, cmd;
    if (d) {
        Battle_SetChain(battle, 0);
        turn = ((Bat *)battle)->side[i].chainCount;
        cmd = ((Bat *)battle)->side[i].cmd[battle->actionIdx];
    } else {
        Battle_IncChain(battle);
        turn = ((Bat *)battle)->side[i].chainCount;
        cmd = ((Bat *)battle)->side[i].cmd[battle->actionIdx];
    }
    o = i == 0;
    ((Bat *)battle)->side[i].action = Battle_GetUnitActionForCmd(battle, i, cmd, turn % 3);
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    if (unit)
        ((Unit2 *)unit)->flags |= 0x10;
    if (c) {
        ((Bat *)battle)->side[o].action =
            Battle_GetUnitActionForCmd(battle, o, ((Bat *)battle)->side[o].cmd[battle->actionIdx], 0);
    } else {
        int r = Battle_GetUnitActionForCmd(battle, o, ((Bat *)battle)->side[o].cmd[battle->actionIdx], 0);
        if (((Bat *)battle)->side[i].action == 8) {
            if (r == 8) {
                battle->unitFlags[o] |= 2;
                battle->unitFlags[o] |= 4;
            } else {
                ((Bat *)battle)->side[o].action = r;
                BattleUnit *unit = Battle_UnitAt(battle->units, o);
                ((Unit2 *)unit)->flags |= 0x10;
                ((Unit2 *)unit)->flags |= 0x80;
            }
        } else {
            battle->unitFlags[o] |= 2;
            battle->unitFlags[o] |= 4;
        }
    }
}

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void AddTo(Pos3W &a, const Pos3W &b)
{
    Pos3W n;
    Pos3W *p = &n;
    Add(n, a, b);
    a = n;
}

inline void Rot(Pos3W &q, const Pos3W &a, float k, Pos3W &n)
{
    Pos3W *w = &q;
    Normalize(n, a);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&n, k);
}

void Battle_OffsetSupportPos(Battle *battle, Pos3W *dir, Pos3W *pos, bool side, int flag)
{
    float w = 0.4f, f;
    if (!flag)
        f = -1.0f;
    else
        f = -4.7f;
    if (side && At(battle->units, 1)) {
        if (At(battle->units, 1)->kind == CHARA_KIARA) {
            w = 1.0f;
            f = -1.0f;
        }
    } else if (!side && At(battle->units, 0)) {
        if (At(battle->units, 0)->kind == CHARA_ARCHER || At(battle->units, 0)->kind == CHARA_GILGAMESH) {
            if (!flag)
                f = -1.3f;
        }
    }
    if (!flag) {
        Pos3W s, n;
        if (side) {
            Pos3W s, q, n;
            Rot(q, *dir, 1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        } else {
            Pos3W s, q, n;
            Rot(q, *dir, -1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        }
        Normalize(n, *dir);
        Mul(s, n, f);
        AddTo(*pos, s);
    } else {
        Pos3W s, n;
        if (side) {
            Pos3W s, q, n;
            Rot(q, *dir, 1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        } else {
            Pos3W s, q, n;
            Rot(q, *dir, -1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        }
        Normalize(n, *dir);
        Mul(s, n, f);
        AddTo(*pos, s);
    }
}

struct CanUseHouguBattleView : Battle {
    bool Flag(int m) { return (flags & m) != 0; }
};

bool Battle_CanUseHougu(int i)
{
    CanUseHouguBattleView *battle = ((CanUseHouguBattleView *)Battle_Get());
    if (!battle)
        return 0;
    bool r = 1;
    if (i == 0) {
        BattleUnit *unit = battle->unitArray.At(i);
        if (!unit)
            r = 0;
        else {
            int turn = battle->turn + 1;
            bool lock = battle->Flag(0x80) || battle->Flag(0x100);
            BattleSide *sd = battle->side;
            int busy = (i + sd)->houguCount != 0;
            bool idle = !(unit->houguUses | busy);
            BattleUnitArray &l = battle->unitArray;
            BattleUnit *e = l.u[1];

            switch (unit->kind) {
            case 0x11:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = (turn > 3 && idle) ? !lock : 0;
                break;
            case 0x12:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = (unit->chargeLevel > 5 && unit->chargeLevel != 10 && !busy && idle) ? !lock : 0;
                break;
            case 0x13:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = ((int)unit->uses > 8 && !busy && idle) ? !lock : 0;
                break;
            case 0x14:
                bool q = idle;
                if (e->kind != 0x97) {
                    int low =
                        (turn > 4 && ((int *)unit->foe) && Chara_GetHpPercent((Actor *)(*((int *)unit->foe))) < 30.0f)
                            ? 1
                            : 0;
                    q = low & !busy & (idle != 0);
                }
                r = q;
                break;
            case 0x26: {
                int low = Chara_GetHpPercent(unit->actor) <= 50.0f;
                r = low & !busy & (idle != 0);
                break;
            }
            }
        }
        if (r)
            r = Chara_GetSkill(unit->actor, 10, 1, 0) != -1;
    }
    return r;
}

struct UpdateHitsView {
    int a, b, c, d, e, f, g, h;
};

struct UpdateHitsBattleUnitView : BattleUnit {
    void Inc()
    {
        int v = ++hitCount;
        int r = 0;
        bool n = v < r;
        if (!n) {
            r = 99;
            if (!(r < v))
                r = v;
        }
        hitCount = r;
    }
};

struct UpdateHitsBattleHudView : BattleHud {
    void Set1(int i, int v)
    {
        logSlots[i].a = v;
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 0;
        logSlots[i].e = 0;
    }

    void Set2(int i, int v, int u)
    {
        logSlots[i].a = v;
        logSlots[i].b = u;
        logSlots[i].c = 0;
        logSlots[i].d = 1;
    }

    void Set3(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    void Set5(int i, int v)
    {
        if (logSlots[i].e == 0) {
            logSlots[i].a = v;
            logSlots[i].b = -1;
            logSlots[i].c = 0;
            logSlots[i].d = 0;
            logSlots[i].e = 1;
        }
    }
};

struct UpdateHitsAR {
    int v[2];

    int At(int i) const { return v[i]; }
};

extern "C" {
int BattleUnit_ApplyHit(UpdateHitsBattleUnitView *, UpdateHitsView, bool);
}

inline bool Has(int f, int m)
{
    return (f & m) != 0;
}

void Battle_UpdateHits(Battle *battle)
{
    int id[2];
    unsigned char b[2];
    b[0] = 0;
    b[1] = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        id[i] = -1;
        UpdateHitsBattleUnitView *unit = (UpdateHitsBattleUnitView *)battle->unitArray.At(i);
        UpdateHitsBattleUnitView *foe = (UpdateHitsBattleUnitView *)unit->foe;
        if (unit) {
            if (BattleUnit_TakeHit(unit)) {
                bool m = false;
                if ((*(UpdateHitsAR *)battle->actions).At(battle->actionIdx) == 7 ||
                    (*(UpdateHitsAR *)battle->actions).At(battle->actionIdx) == 8)
                    m = true;
                else if (battle->stateFlags & 2) {
                    if (!(battle->unitFlags[i] & 8)) {
                        UpdateHitsView p = (*(UpdateHitsView *)&unit->hitDamage);
                        id[i] = BattleUnit_ApplyHit(foe, p, Has(battle->unitFlags[i], 0x10));
                        b[i] = 1;
                    } else if (i == 0) {
                        BattleUnit_CreateEffect((EventState *)unit, 0x1008000, 8, 0x60, 0, 0);
                        List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
                        List_ClearNoFail_0899EFF8((ListHead *)&foe->pendingEntries);
                        battle->unitFlags[0] |= 0x40;
                        battle->unitFlags[1] |= 0x40;
                        battle->helpKinds[1] = 2;
                        battle->helpKinds[0] = 2;
                    }
                } else {
                    UpdateHitsView p = (*(UpdateHitsView *)&unit->hitDamage);
                    id[i] = BattleUnit_ApplyHit(foe, p, Has(battle->unitFlags[i], 0x10));
                    UpdateHitsView x, y;
                    UpdateHitsView *px = &x, *py = &y;
                    b[i] = 1;
                }
                if (Has(unit->condFlags, 0x80) && !m) {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
                    b[i] = 0;
                }
                if ((battle->unitFlags[i] & 8) && !m) {
                    battle->endFlags |= 1;
                    battle->endDelay = g_Battle->camera->evenView.endDelay;
                } else if ((battle->unitFlags[i] & 0x10) && !m) {
                    battle->endFlags |= 2;
                    battle->endDelay = g_Battle->camera->finishView.endDelay;
                }
                if (!m) {
                    if (!(battle->unitFlags[i] & 8) && !(battle->unitFlags[i] & 0x10)) {
                        unit->Inc();
                        foe->hitCount = 0;
                        foe->damageTotal = 0;
                        foe->hitFlags = 0;
                    } else {
                        if (unit->hitCount == 0)
                            unit->hitCount = 1;
                    }
                }
                if (battle->logRequests[i].kind != 0 && !(battle->unitFlags[o] & 0x20)) {
                    BattleHud_SetLog(((UpdateHitsBattleHudView *)battle->hud), i, 0);
                    if (battle->logRequests[i].kind == 1) {
                        ((UpdateHitsBattleHudView *)battle->hud)->Set1(i, battle->logRequests[i].chain);
                    } else if (battle->logRequests[i].kind == 2) {
                        ((UpdateHitsBattleHudView *)battle->hud)
                            ->Set2(i, battle->logRequests[i].chain, battle->logRequests[i].chainIndex);
                    } else if (battle->logRequests[i].kind == 3) {
                        ((UpdateHitsBattleHudView *)battle->hud)->Set3(i);
                    }
                    if (battle->logRequests[o].kind == 3) {
                        ((UpdateHitsBattleHudView *)battle->hud)->Set3(o);
                        battle->logRequests[o].kind = 0;
                    }
                    battle->logRequests[i].kind = 0;
                } else if (battle->stateFlags & 0x84) {
                    if (battle->logRequests[i].kind == 0) {
                        BattleHud_SetLog(((UpdateHitsBattleHudView *)battle->hud), i, 1);
                        ((UpdateHitsBattleHudView *)battle->hud)->Set5(i, battle->logRequests[i].chain);
                    }
                    battle->logRequests[i].kind = 0;
                }
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        UpdateHitsBattleUnitView *unit = (UpdateHitsBattleUnitView *)battle->unitArray.At(i);
        UpdateHitsBattleUnitView *foe = (UpdateHitsBattleUnitView *)unit->foe;
        if (unit) {
            if (b[i]) {
                if (id[i] != -1) {
                    BattleUnit_StartAction(foe, id[i]);
                    BattleUnit_UpdateScript(foe);
                }
                bool x = Has(battle->unitFlags[i], 0x10), y = Has(unit->condFlags, 0x80);
                int z = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
                BattleUnit_PrepareHit((BattleUnitView *)unit, x, y, z, battle->side[i].chainCount);
            }
        }
    }
}

int Battle_CountUnitSkills(int index)
{
    Battle *battle = Battle_Get();
    int result = 0;
    if (battle) {
        int has = Battle_UnitAt(battle->units, index) != 0;
        if (has) {
            BattleUnit *unit = Battle_UnitAt(battle->units, index);
            result = Chara_CountSkills((int)unit->actor);
        }
    }
    return result;
}
