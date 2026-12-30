#include "game/battle_param.h"
#include "game/force_inline.h"
#include "game/action_funcs.h"
#include "game/actor.h"
#include "game/atrac.h"
#include "game/battle.h"
#include "game/battle_action_funcs.h"
#include "game/battle_camera.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_fade.h"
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
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/effect_system_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/hit_effect_params.h"
#include "game/hud_help_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/look_at_funcs.h"
#include "game/new_skill_params.h"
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
extern const char s_skl_name_pc_2[1], s_skl_name_enm_2[1], s_skl_name_pc[1], s_skl_name_enm[1];
}

unsigned int Battle_GetActionTime(int action, const unsigned int *times)
{
    int none = 0;
    switch (action) {
    case 9:
        return times[0];
    case 10:
        return times[1];
    case 11:
        return times[2];
    case 12:
        return times[3];
    case 13:
        return times[4];
    case 14:
        return times[5];
    case 15:
        return times[6];
    case 16:
        return times[7];
    case 17:
        return times[8];
    default:
        return none;
    }
}

struct TalkPair {
    int kind[2];
    int type[2];
};

void Battle_PlayExtraAttackTalk(int act, int who, BattleUnit *self, BattleUnit *other)
{
    if (self && other) {
        TalkPair pair;
        TalkPair *w2 = &pair;
        int o = who == 0;
        w2->kind[who] = self->kind;
        w2->kind[o] = other->kind;
        w2->type[who] = Chara_GetKind(self->actor);
        w2->type[o] = Chara_GetKind(other->actor);
        BattleUnit *tgt = 0;
        int msg = -1;
        if (pair.type[0] == 1 && !CharaId_IsSilentServant(pair.kind[0])) {
            Rng rng;
            if (who == 0) {
                int sel = -1;
                if (pair.type[1] == 1) {
                    if (act == 2 && rng.Next() % 2 == 0)
                        sel = 0;
                    else if (other->master) {
                        if (BattleUnit_IsServant(other))
                            sel = rng.Next() % 2 + 1;
                        else {
                            sel = 1;
                        }
                    } else if (BattleUnit_IsServant(other))
                        sel = 2;
                } else if (pair.kind[1] == 0x65 && other->master) {
                    int x = 0;
                    if (act != 2 || rng.Next() % 2)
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
                if (pair.type[1] == 1) {
                    if (self->master) {
                        sel = (BattleUnit_IsServant(self)) ? rng.Next() % 2 : 0;
                    } else {
                        sel = 0;
                    }
                } else {
                    sel = 0;
                    if (pair.kind[1] == 0x65 && other->master)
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
    if (battle->stateFlags & BATTLE_STEP_RESOLVE) {
        Battle_ResolveAction(battle);
    } else if (battle->stateFlags & BATTLE_STEP_UNIT_ACTIONS) {
        result = Battle_UpdateUnitActions(battle);
    } else if ((battle->stateFlags & BATTLE_STEP_EXTRA_ATTACK) ||
               (battle->stateFlags & BATTLE_STEP_SECOND_EXTRA_ATTACK)) {
        result = Battle_UpdateExtraAttack(battle);
    } else if (battle->stateFlags & BATTLE_STEP_SUPPORT) {
        result = Battle_UpdateSupportAction(battle);
    } else if (battle->stateFlags & BATTLE_STEP_HOUGU_FIELD_END) {
        battle->stateFlags &= ~BATTLE_STEP_HOUGU_FIELD_END;
        result = Battle_NextAction(battle);
    } else if (battle->stateFlags & BATTLE_STEP_REVIVE) {
        result = Battle_UpdateRevive(battle);
    } else if (battle->stateFlags & BATTLE_STEP_FOE_SKILL) {
        result = Battle_UpdateFoeSkill10(battle);
    } else if (battle->stateFlags & BATTLE_STEP_EXTRA_SKILL) {
        result = Battle_UpdateExtraSkill(battle);
    }
    if (battle->resultFlags)
        Battle_Finish((Battle *)(int)battle);
    return result;
}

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
        state->stateFlags |= BATTLE_STEP_SUPPORT;
        Battle_StartSupportAction(state);
    } else if (Battle_HasExtraSkillAt(state, state->actionIdx)) {
        state->stateFlags |= BATTLE_STEP_EXTRA_SKILL;
        Battle_StartExtraSkill(state);
    } else {
        state->stateFlags |= BATTLE_STEP_RESOLVE;
    }
    state->betweenActions = 0;
    BattleHud *display = Battle_GetHud();
    if (display) {
        display->logLevel = 1;
        display->logFrame = 0;
        display->logId = 0;
        BattleHud_HideTurnCount(display);
    }
}

void Battle_StartActions(Battle *battle)
{
    unsigned char ok[2];
    for (int i = 0; i < 2; i++) {
        ok[i] = 0;
        battle->side[i].acting = 1;
        if (!(battle->unitFlags[i] & UNIT_ACTION_STARTED) && !(battle->unitFlags[i] & UNIT_ACTION_NONE) &&
            !(battle->unitFlags[i] & UNIT_ACTION_WAITS_FOR_FOE) && !(battle->unitFlags[i] & UNIT_ACTION_DELAYED) &&
            !(battle->unitFlags[i] & UNIT_ACTION_IDLES))
            ok[i] = Battle_StartUnitAction(battle, i, 1);
    }
    for (int i = 0; i < 2; i++) {
        if (ok[i])
            Battle_PrepareUnitHit(
                battle, i, BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]), battle->side[i].chainPos);
    }
    battle->winFlags = 0;
    battle->betweenActions = 1;
}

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
        battle->stateFlags |= BATTLE_STEP_EXTRA_ATTACK;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x12, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    } else if (n == 2) {
        battle->stateFlags |= BATTLE_STEP_SECOND_EXTRA_ATTACK;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x13, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    }
    BattleHud_ShowExtraAttack(battle->hud);
    int z = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, z, 0, 0x7F, 0x40);
    BattleHud *battleHud = battle->hud;
    battleHud->logLevel = 7;
    battleHud->logFrame = 0;
    battleHud->logId = 0;
    if (battle->extraAttacker == 0) {
        battle->hud->CloseChain(battle->extraAttacker, (battle->side[battle->extraAttacker].chainCount - 1) % 6 + 1);
    }
    Battle_PlayExtraAttackTalk(n, battle->extraAttacker, unit, (BattleUnit *)f4);
}

int Battle_UpdateExtraAttack(Battle *view)
{
    int r = 0;
    BattleUnit *unit = At(view->units, view->extraAttacker);
    if (unit && BattleUnit_IsActionDone(unit)) {
        view->extraAttacker = -1;
        BattleHud_SetHelpText(view->hud, 0, 0);
        if (!Battle_CheckDown(view, 0)) {
            view->ClearState(BATTLE_STEP_EXTRA_ATTACK);
            view->ClearState(BATTLE_STEP_SECOND_EXTRA_ATTACK);
            if (Battle_HasRevive(view)) {
                view->stateFlags |= BATTLE_STEP_REVIVE;
                Battle_StartRevive(view);
            } else if (Battle_HasFoeSkill10(view)) {
                view->stateFlags |= BATTLE_STEP_FOE_SKILL;
                Battle_StartFoeSkill10(view);
            } else if (Battle_IsHouguFieldOver(view)) {
                view->stateFlags |= BATTLE_STEP_HOUGU_FIELD_END;
                Battle_StartHouguFieldEnd(view);
            } else
                r = Battle_NextAction(view);
        }
    }
    return r;
}

int Battle_HasSupportAction(Battle *battle)
{
    int i, r = 0;
    battle->supportSide = -1;
    for (i = 0; i < 2; i++) {
        switch (battle->side[i].support.kind) {
        case 0:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].support.category != -1 &&
                battle->side[i].support.item != -1)
                r = 1;
            break;
        case 1:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].support.skill != -1)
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
            GameCamera_SetMode(g_Camera, 2, 0);
            GameCamera_SetViewMode(g_Camera, 1, 1);
            GameCamera_SetBattleMode(g_Camera, 4);
            battle->stateFlags &= ~BATTLE_STEP_SUPPORT;
            if (Battle_HasRevive(battle)) {
                battle->stateFlags |= BATTLE_STEP_REVIVE;
                Battle_StartRevive(battle);
            } else if (Battle_HasSupportAction(battle)) {
                battle->stateFlags |= BATTLE_STEP_SUPPORT;
                Battle_StartSupportAction(battle);
            } else if (Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
                battle->stateFlags |= BATTLE_STEP_EXTRA_SKILL;
                Battle_StartExtraSkill(battle);
            } else {
                battle->stateFlags |= BATTLE_STEP_RESOLVE;
            }
        }
    }
    return r;
}

int Battle_IsHouguFieldOver(Battle *battle)
{
    int slot = BattleEffect_GetFieldSlot();
    bool over = (slot == 1 || slot == 2) && battle->houguFieldTurns <= 0;
    return over;
}

struct BattleReference {
    Battle *pointer;

    BattleReference(Battle *value) : pointer(value) {}
};

void Battle_StartHouguFieldEnd(Battle *battle)
{
    battle->timeFlags |= BATTLE_TIME_FROZEN;
    battle->freezeFrames = 10;
    g_BattleFadeEffect->time = 0;
    g_BattleFadeEffect->length = 5;
    g_BattleFadeEffect->from = 0xFFFFFF;
    g_BattleFadeEffect->to = -1;
    g_BattleFadeEffect->blend = -1;

    Sound *sound = g_Sound;
    Atrac *stream = (Atrac *)&sound->channels;
    if (stream->voiceId != battle->track) {
        BattleReference saved(battle);
        int fadeTicks = 15;
        Sound_StopVoice(sound, 0, 15);
        Battle *current = saved.pointer;
        current->trackPending = 1;
        current->trackFade = fadeTicks;
    }
}

inline BattleUnit **SideUnits(Battle *battle)
{
    return battle->units;
}

void Battle_EndHouguField(Battle *battle)
{
    if (battle->freezeFrames == 5) {
        int slot = BattleEffect_GetFieldSlot();
        if (slot == 1) {
            SideUnits(battle)[0]->chargeLevel = 0;
        } else if (slot == 2) {
            SideUnits(battle)[1]->chargeLevel = 0;
            battle->timeFlags |= BATTLE_FOE_CHARGE_BROKEN;
        }
        BattleEffect_SetFieldSlot(0);
        BattleEffect_SetBaseFieldSlot(0);
        BattleEffect_RestoreFieldBloom(0);
        Battle_BindFieldTint(battle);
        g_BattleFadeEffect->time = 0;
        g_BattleFadeEffect->length = 5;
        g_BattleFadeEffect->from = -1;
        g_BattleFadeEffect->to = 0xFFFFFF;
        g_BattleFadeEffect->blend = -1;
    }
}

int Battle_HasRevive(Battle *battle)
{
    int revive = 0;
    if (battle->revived[0] || battle->revived[1])
        revive = 1;
    return revive & 0xFF;
}

void Battle_StartRevive(Battle *battle)
{
    BattleUnit **units = battle->units;
    if (battle->revived[0] && battle->revived[1]) {
        for (int i = 0; i < 2; i++) {
            BattleUnit *unit = At(units, i);
            int dmg = (int)((float)(Chara_GetMaxHp(unit->actor) * battle->reviveHpPercent[i]) / 100.0f);
            BattleHud_ShowRecovery(g_Battle->hud, unit->side, dmg, -1, 12, 0, 0, 0);
            Chara_SetHp(unit->actor, dmg);
            HitEffectParams hit;
            hit.sound = 100;
            hit.bone = 0;
            hit.effect = 0x103401E;
            BattleUnit_StartHitEffect(unit, hit);
            if (i == 0)
                BattleUnit_PlayVoice(unit, 0x15, 0);
        }
    } else {
        for (int i = 0; i < 2; i++)
            if (battle->revived[i])
                BattleUnit_StartAction(At(units, i), 6);
    }
}

int Battle_UpdateRevive(Battle *battle)
{
    int res = 0;
    int n = 0;
    if (battle->revived[0] && battle->revived[1]) {
        if (!Sound_IsStreamPlaying(g_Sound, 1))
            n = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            bool has = At(battle->units, i) != 0;
            if (has) {
                BattleUnit *unit = At(battle->units, i);
                if (unit->state == 6 && battle->revived[i]) {
                    if (BattleUnit_IsActionDone(unit)) {
                        BattleUnit_StartAction(unit, 7);
                        int dmg = (int)((float)(Chara_GetMaxHp(unit->actor) * battle->reviveHpPercent[i]) / 100.0f);
                        BattleHud_ShowRecovery(g_Battle->hud, unit->side, dmg, -1, 12, 0, 0, 0);
                        Chara_SetHp(unit->actor, dmg);
                        HitEffectParams hit;
                        hit.sound = 100;
                        int act = 0;
                        if (unit->kind == 0x16)
                            act = 4;

                        hit.bone = act;
                        hit.effect = 0x103401E;

                        BattleUnit_StartHitEffect(unit, hit);
                    }
                } else if (unit->state != 7)
                    n++;
            } else
                n++;
        }
    }
    if (n >= 4) {
        battle->stateFlags &= ~BATTLE_STEP_REVIVE;
        battle->revived[1] = 0;
        battle->revived[0] = 0;
        if (Battle_HasSupportAction(battle)) {
            battle->stateFlags |= BATTLE_STEP_SUPPORT;
            Battle_StartSupportAction(battle);
        } else if (battle->extraAttacker != -1)
            Battle_StartExtraAttack(battle);
        else if (Battle_HasFoeSkill10(battle)) {
            battle->stateFlags |= BATTLE_STEP_FOE_SKILL;
            Battle_StartFoeSkill10(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= BATTLE_STEP_HOUGU_FIELD_END;
            Battle_StartHouguFieldEnd(battle);
        } else if (battle->stateFlags & BATTLE_STEP_EXTRA_SKILL) {
            battle->stateFlags &= ~BATTLE_STEP_EXTRA_SKILL;
            battle->stateFlags |= BATTLE_STEP_RESOLVE;
        } else
            res = Battle_NextAction(battle);
    }
    return res;
}

int Battle_HasFoeSkill10(void *unused)
{
    return 0;
}

void Battle_StartFoeSkill10(Battle *battle)
{
    g_FoeSkill10Used = 1;
    BattleUnit **units = battle->units;
    int id = Chara_GetSkill(units[1]->actor, 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud_SetHelpText(battle->hud, (const char *)(int)ChaData_Text1(id), (void *)diff);
        for (int i = 0; i < 2; i++) {
            if (battle->hud->GetSlot(i)->state != -1 && battle->hud->GetSlot(i)->chain != -1)
                battle->hud->CloseChain(i);
        }
        BattleUnit_StartAction(units[0], 0);
        units[0]->ClearEffect(0, 0x18);
        units[0]->ClearEffect(0, 0x16);
        units[1]->ClearStun();
    }
}

int Battle_UpdateFoeSkill10(Battle *battle)
{
    int result = 0;
    void **units = (void **)battle->units;
    if (BattleUnit_IsActionDone((BattleUnit *)units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        battle->stateFlags &= ~BATTLE_STEP_FOE_SKILL;
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= BATTLE_STEP_REVIVE;
            Battle_StartRevive(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= BATTLE_STEP_HOUGU_FIELD_END;
            Battle_StartHouguFieldEnd(battle);
        } else {
            result = Battle_NextAction(battle);
        }
    }
    return result;
}

inline void Learn(Battle *battle, int id, bool on)
{
    if (id != -1) {
        Battle_StartSkill(g_Battle, on, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud *battleHud = battle->hud;
        BattleHud_SetHelpText(battleHud, (const char *)(int)ChaData_Text1(id), (void *)diff);
        for (int i = 0; i < 2; i++) {
            if (battle->hud->GetSlot(i)->state != -1 && battle->hud->GetSlot(i)->chain != -1)
                battle->hud->CloseChain(i);
        }
    }
}

void Battle_StartExtraSkill(Battle *view)
{
    int id = 0x161;
    Learn(view, id, 1);
    BattleUnit **units = view->units;
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *unit = units[1];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    Battle_SetChain(view, 0);
    view->winFlags = 0;
    view->side[0].chainPos = 0;
    view->side[0].chainCount = 0;
    view->side[1].chainPos = 0;
    view->side[1].chainCount = 0;
    if (view->actionIdx == 0)
        view->hud->ShowTurn(1, 0, 0);
    else
        view->hud->ShowTurn(view->actionIdx + 1, 0, 0);
    view->timeFlags |= BATTLE_TURN_SHOWN;
    BattleHud *hud = view->hud;
    if (hud && hud->helpFrame < 0) {
        int side = -1;
        int res = -1;
        if (view->HasState(BATTLE_STEP_EXTRA_SKILL)) {
            side = 1;
            res = 0x1F400C8;
        }
        if (side != -1 && res != -1) {
            int k = 4;
            HudHelp_Set((HudHelp *)&hud->helpFrame, k, side, res);
            if (side == 0) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_pc, view->hud->helpPart);
            } else if (side == 1) {
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_enm, 1);
                Layout_ShowPartNamed(&view->hud->helpLayout, s_skl_name_pc, 0);
                Layout_SetPartNamed(&view->hud->helpLayout, s_skl_name_enm, view->hud->helpPart);
            }
        }
    }
}

int Battle_UpdateExtraSkill(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(battle, 0)) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        if (Battle_HasRevive(battle)) {
            battle->stateFlags |= BATTLE_STEP_REVIVE;
            Battle_StartRevive(battle);
        } else {
            battle->stateFlags &= ~BATTLE_STEP_EXTRA_SKILL;
            battle->stateFlags |= BATTLE_STEP_RESOLVE;
        }
    }
    return r;
}

inline int At(const HudTurn *turns, int i)
{
    if (i < 0 || (unsigned int)i >= 2)
        return 0;
    return turns[i].id;
}

struct ResolveActionBattleHudView : BattleHud {
    const HudSlot &Ge(int i) const { return logSlots[i]; }

    int Gv(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        const HudTurn &p = logTurns[i];
        return p.id;
    }

    int Gw(int i) const { return At(logTurns, i); }

    int Gx(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : logTurns[i].id; }

    void St(int i, int s)
    {
        logTurns[i].id = s;
        logTurns[i].state = 0;
        logTurns[i].time = 0;
    }

    void Hit(int i)
    {
        logSlots[i].kind = -1;
        logSlots[i].time = 0;
        logSlots[i].state = 2;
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

inline void St(Battle *battle, int i, int id)
{
    ResolveActionBattleHudView *battleHud = ((ResolveActionBattleHudView *)battle->hud);
    battleHud->logTurns[i].id = id;
    battleHud->logTurns[i].state = 0;
    battleHud->logTurns[i].time = 0;
}

inline unsigned char Lk(const BattleSide *battleSide, int i, int t)
{
    return battleSide[i].paralyzed[t];
}

inline void SetT(Battle *battle, int i, int kind, int b, int chainIndex)
{
    battle->logRequests[i].kind = kind;
    battle->logRequests[i].chain = b;
    battle->logRequests[i].chainIndex = chainIndex;
}

inline void Se2(int n, bool c)
{
    Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40);
}

inline void Se(int n)
{
    Se2(n, 1);
}

inline void Draw(Battle *battle)
{
    for (int j = 0; j < 2; j++) {
        battle->helpKinds[j] = 0xF;
        battle->unitFlags[j] |= UNIT_ACTION_GUARDS;
        battle->unitFlags[j] |= UNIT_ACTION_NO_COUNTER;
    }
    GameCamera_SetMode(g_Camera, 0xE, 0);
}

inline void Miss(Battle *battle)
{
    for (int j = 0; j < 2; j++) {
        battle->helpKinds[j] = 0xF;
        battle->unitFlags[j] |= UNIT_ACTION_IDLES;
    }
    GameCamera_SetMode(g_Camera, 0xE, 0);
}

inline int L39(BattleUnitArray &l, int i)
{
    BattleUnit *unit = l.At(i);
    return unit->actionTimes;
}

inline int PI(Battle *battle, BattleUnitArray &l, int i)
{
    return Battle_GetActionTime(battle->side[i].action, (const unsigned int *)L39(l, i));
}

inline void Dn(Battle *battle, bool *done, int i, int id)
{
    done[i] = 1;
    {
        ResolveActionBattleHudView *battleHud = ((Hv *)battle)->v[0xF8];
        battleHud->logTurns[i].id = id;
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

static inline void StoreTurnResults(Battle *battle, int best)
{
    if (best == 0) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (best == 1) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~BATTLE_IS_PERFECT;
    } else if (best == 2) {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
        battle->perfectFlags &= ~BATTLE_IS_PERFECT;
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
        battle->perfectFlags &= ~BATTLE_IS_PERFECT;
    } else {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
    }
}

static inline void SetEvenOutcome(Battle *battle, int same)
{
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        int a = PI(battle, battle->unitArray, i), b = PI(battle, battle->unitArray, o);
        if (b < a)
            battle->helpKinds[o] = a - b;
        if (same)
            battle->unitFlags[i] |= UNIT_ACTION_EVEN;
        else {
            {
                BattleUnit *unit = battle->unitArray.At(i);
                unit->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->unitFlags[i] |= UNIT_ACTION_BOTH_HIT;
        }
    }
}

FORCE_INLINE void CheckBlockedCmd(Battle *battle, bool (&done)[2], int i, BattleUnit *unit, void *c)
{
    if (unit->stunTurns > 0)
        Dn(battle, done, i, 2);
    else if (Bt(unit->statusMask, UNIT_LOCKED_ATTACK) && BattleCmd_IsAttack((int)c))
        Dn(battle, done, i, 3);
    else if ((unit->statusMask & UNIT_LOCKED_BREAK) && BattleCmd_IsBreak((int)c))
        Dn(battle, done, i, 3);
    else if (Bt(unit->statusMask, UNIT_LOCKED_GUARD) && BattleCmd_IsGuard((int)c))
        Dn(battle, done, i, 3);
    else if (Bt(unit->statusMask, UNIT_LOCKED_SKILL) && BattleCmd_IsSkill((int)c))
        Dn(battle, done, i, 3);
    else if (Bt(unit->ailmentFlags, AILMENT_PARALYSIS) && Lk(battle->side, i, battle->actionIdx))
        Dn(battle, done, i, 4);
}

FORCE_INLINE void UpdateChains(Battle *battle, int best)
{
    battle->stateFlags &= ~BATTLE_STEP_RESOLVE;
    int hit = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        if (best == i && !(battle->unitFlags[i] & UNIT_ACTION_NO_COUNTER)) {
            int n = battle->side[i].chainCount % 6 + 1;
            battle->side[i].chainPos = n;
            int k = n - 1;
            if (n == 1) {
                SetT(battle, i, 1, n, -1);
                hit = 1;
                if (((ResolveActionBattleHudView *)battle->hud)->Ge(o).state != -1 &&
                    ((ResolveActionBattleHudView *)battle->hud)->Ge(o).chain != -1)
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
                if (battle->unitFlags[i] & UNIT_ACTION_NO_COUNTER)
                    w = 1;
            battle->side[i].skillUsed[battle->actionIdx] = w;
            battle->side[i].chainPos = 0;
            battle->side[i].chainCount = 0;
        }
        if (((Hv *)battle)->v[0xF8]->Gw(i) == -1) {
            if ((battle->unitFlags[i] & UNIT_ACTION_NONE) &&
                BattleCmd_IsSkill((battle->side[i].cmd[battle->actionIdx]))) {
                St(battle, i, 0);
                Se(0x72);
            }
            if (!battle->side[i].cmd[battle->actionIdx])
                St(battle, i, 1);
        }
    }
    if (!hit)
        for (int i = 0; i < 2; i++) {
            if (((ResolveActionBattleHudView *)battle->hud)->Ge(i).state != -1 &&
                ((ResolveActionBattleHudView *)battle->hud)->Ge(i).chain != -1) {
                if ((battle->side[0].action == 8 && battle->side[1].action != 0) || (best >= 3 && best < 7))
                    ((ResolveActionBattleHudView *)battle->hud)->Hit(i);
                else
                    SetT(battle, i, 3, -1, -1);
            }
        }
    StoreTurnResults(battle, best);
    battle->actions[battle->actionIdx] = best;
    battle->stateFlags |= BATTLE_STEP_UNIT_ACTIONS;
    Battle_StartActions(battle);
    battle->judgeResult = -1;
}

static inline void ResetTurn(Battle *battle)
{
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
}

static inline void LetFoeActFirst(Battle *battle, int (&ids)[2])
{
    BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
    BattleUnit_UpdateScript(Gr(battle->unitArray.u, 1));
    BattleUnit_Update(Gr(battle->unitArray.u, 1));
    if (ids[0] == 8)
        BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 8);
    else {
        BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
        battle->unitFlags[0] |= UNIT_ACTION_WAITS_FOR_FOE;
    }
}

static inline void StopBlockedUnit(Battle *battle, int i, BattleUnit *unit)
{
    BattleUnit_StartAction(unit, 0);
    if (i == 0 && (battle->winFlags & BATTLE_PLAYER_WINS_NEXT)) {
        Battle_SetChain(battle, 0);
        battle->winFlags &= ~BATTLE_PLAYER_WINS_NEXT;
    } else if (i == 1 && (battle->winFlags & BATTLE_FOE_WINS_NEXT)) {
        Battle_SetChain(battle, 0);
        battle->winFlags &= ~BATTLE_FOE_WINS_NEXT;
    }
    if (((ResolveActionBattleHudView *)battle->hud)->Ge(i).state != -1 &&
        ((ResolveActionBattleHudView *)battle->hud)->Ge(i).chain != -1)
        ((ResolveActionBattleHudView *)battle->hud)->Hit(i);
}

FORCE_INLINE unsigned char FindBlockedCmds(Battle *battle, bool (&done)[2], unsigned char any)
{
    for (int i = 0; i < 2; i++) {
        done[i] = 0;
        BattleUnit *unit = battle->unitArray.At(i);
        if (!unit)
            continue;
        void *c = (void *)battle->side[i].cmd[battle->actionIdx];
        CheckBlockedCmd(battle, done, i, unit, c);
        if (done[i]) {
            any = 1;
            StopBlockedUnit(battle, i, unit);
        }
    }
    return any;
}

void Battle_ResolveAction(Battle *battle)
{
    bool b4 = (battle->timeFlags & BATTLE_TURN_SHOWN) != 0,
         b8 = (battle->timeFlags & BATTLE_FOE_ARCHER_USED_HOUGU) != 0,
         b10 = (battle->timeFlags & BATTLE_FOE_CHARGE_BROKEN) != 0,
         b20 = (battle->timeFlags & BATTLE_FOE_HOUGU_COUNTED) != 0;
    battle->timeFlags = 0;
    if (b8)
        battle->timeFlags |= BATTLE_FOE_ARCHER_USED_HOUGU;
    if (b10)
        battle->timeFlags |= BATTLE_FOE_CHARGE_BROKEN;
    if (b20)
        battle->timeFlags |= BATTLE_FOE_HOUGU_COUNTED;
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
    ResetTurn(battle);
    bool done[2];
    unsigned char any = 0;
    any = FindBlockedCmds(battle, done, any);
    if (any) {
        if (done[0] && done[1]) {
            best = 2;
            battle->unitFlags[0] |= UNIT_ACTION_NONE;
            battle->unitFlags[1] |= UNIT_ACTION_NONE;
        } else
            for (int i = 0; i < 2; i++) {
                int o = i == 0;
                if (!done[i]) {
                    int id;
                    if (i == 0 && (battle->winFlags & BATTLE_PLAYER_WINS_NEXT)) {
                        Battle_SelectUnitAction(battle, 0, 0, 0);
                        best = 0;
                        id = battle->side[i].action;
                    } else if (i == 1 && (battle->winFlags & BATTLE_FOE_WINS_NEXT)) {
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
                        battle->unitFlags[o] |= UNIT_ACTION_IDLES;
                        Draw(battle);
                    }
                }
            }
    } else if ((battle->winFlags & BATTLE_PLAYER_WINS_NEXT) || (battle->winFlags & BATTLE_FOE_WINS_NEXT)) {
        int w = 1;
        if (battle->winFlags & BATTLE_PLAYER_WINS_NEXT)
            w = 0;
        {
            int z = 0;
            Battle_SelectUnitAction(battle, w, z, 0);
        }
        best = w != 0;
    } else {
        unsigned char q = 0;
        if ((battle->winFlags & BATTLE_PLAYER_FAILS_NEXT) || (battle->winFlags & BATTLE_FOE_FAILS_NEXT))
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
                Battle_GetUnitActionForCmd(battle, i, (battle->side[i].cmd[battle->actionIdx]), r);
            if (!Battle_IsUnitUp(battle, i, battle->actionIdx)) {
                battle->unitFlags[i] |= UNIT_ACTION_NONE;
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
            r = (battle->unitFlags[0] & UNIT_ACTION_NONE) != 0;
        int same = 0;
        best = r;
        if (r == -1)
            Miss(battle);
        else if (r == 2) {
            if (ids[0] == 8 && ids[1] == 8) {
                for (int j = 0; j < 2; j++) {
                    battle->helpKinds[j] = 0xF;
                    battle->unitFlags[j] |= UNIT_ACTION_GUARDS;
                }
                GameCamera_SetMode(g_Camera, 0xE, 0);
                BattleHud_ShowEven(battle->hud);
            }
            if (ids[0] == 8 || ids[1] == 8) {
                for (int j = 0; j < 2; j++)
                    battle->unitFlags[j] |= UNIT_ACTION_EVEN;
            } else {
                Rng g;
                int roll = g.Next() % 100 + 1;
                int th = 0x32;
                if (BattleAction_IsBreak(ids[0]) && BattleAction_IsBreak(ids[1]))
                    th = 0x14;
                else if (BattleAction_IsGuard(ids[0]) && BattleAction_IsGuard(ids[1]))
                    th = 0x21;
                if (th >= roll)
                    same = 1;
                SetEvenOutcome(battle, same);
            }
        } else if (r == 3) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 0));
            BattleUnit_Update(Gr(battle->unitArray.u, 0));
            if (ids[1] == 8)
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 8);
            else {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= UNIT_ACTION_WAITS_FOR_FOE;
            }
        } else if (r == 5) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 0));
            BattleUnit_Update(Gr(battle->unitArray.u, 0));
            if (ids[1] != 8) {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= UNIT_ACTION_NONE;
                battle->unitFlags[1] |= UNIT_ACTION_DONE;
            }
        } else if (r == 4) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            LetFoeActFirst(battle, ids);
        } else if (r == 6) {
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(Gr(battle->unitArray.u, 1), 0);
            BattleUnit_UpdateScript(Gr(battle->unitArray.u, 1));
            BattleUnit_Update(Gr(battle->unitArray.u, 1));
            if (ids[0] != 8) {
                BattleUnit_StartAction(Gr(battle->unitArray.u, 0), 0);
                battle->unitFlags[0] |= UNIT_ACTION_NONE;
                battle->unitFlags[0] |= UNIT_ACTION_DONE;
            }
        } else if (r == 7) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = Battle_GetActionTime(
                battle->side[1].action, (const unsigned int *)(Gr(battle->unitArray.u, 1)->actionTimes));
        } else if (r == 8) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[1] = Battle_GetActionTime(
                battle->side[0].action, (const unsigned int *)(Gr(battle->unitArray.u, 0)->actionTimes));
        } else if (r == 9) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 10) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[1] = 0x270F;
        } else if (r == 11) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 12) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &l = battle->unitArray;
                l.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[1] = 0x270F;
        } else
            for (int i = 0; i < 2; i++) {
                if (battle->unitFlags[i] & UNIT_ACTION_NONE)
                    continue;
                if (BattleAction_IsSkill(ids[i])) {
                    battle->unitFlags[i] |= UNIT_ACTION_NONE;
                    continue;
                }
                if (ids[i] == 0x1F || ids[i] == 0x20) {
                    battle->unitFlags[i] |= UNIT_ACTION_NONE;
                    continue;
                }
                int o = i == 0;
                if (ok) {
                    if (ids[i] == 8 || ids[o] == 8) {
                        if (ids[i] == 8 && i == r) {
                            if ((battle->unitFlags[o] & UNIT_ACTION_NONE) || ids[o] == -1 ||
                                BattleAction_IsSkill(ids[o]) || ids[o] == 0x1F || ids[o] == 0x20)
                                Draw(battle);
                            else {
                                battle->unitFlags[i] |= UNIT_ACTION_GUARDS;
                                battle->helpKinds[i] = PI(battle, battle->unitArray, o) + 9;
                            }
                        } else if (ids[o] == 8 && i != r) {
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= UNIT_COND_ACTION_LANDS;
                            }
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= UNIT_COND_FOE_GUARDS;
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
                        battle->unitFlags[i] |= UNIT_ACTION_NONE;
                        battle->unitFlags[i] |= UNIT_ACTION_DONE;
                    }
                }
                int w = 0;
                if (i == r)
                    w = 1;
                if (w) {
                    BattleUnit *unit = battle->unitArray.At(i);
                    unit->condFlags |= UNIT_COND_ACTION_LANDS;
                }
            }
        if (q)
            Battle_SetChain(battle, 0);
    }
    UpdateChains(battle, best);
}

inline bool Fl(BattleUnit *unit, int m)
{
    return (unit->condFlags & m) != 0;
}

int Battle_StartUnitAction(Battle *view, int idx, int arg)
{
    BattleUnit *unit = At(view->units, idx);
    int res = 0;
    BattleUnit *target;
    view->skillSide = -1;
    view->f458 = 0;
    if (BattleAction_IsSkill(view->side[idx].action) || view->side[idx].action == 0x1F) {
        view->side[idx].chainPos = 0;
        view->side[idx].chainCount = 0;
        Battle_SetChain(view, 0);
        int r;
        if (view->side[idx].action == 0x1F) {
            r = Chara_GetSkill(unit->actor, 10, 1, 0);
            if (idx == 0)
                Var_AddClamp(VAR_HOUGU_USED, 1, 0, 0x98967F);
            view->f458 = 1;
        } else {
            int kd = BattleAction_GetSkillSlot(view->side[idx].action);
            r = Chara_GetSkill(unit->actor, kd, 1, 0);
            if (idx == 0)
                Var_AddClamp(VAR_SKILLS_USED, 1, 0, 0x98967F);
        }
        Battle_StartSkill(g_Battle, idx, r);
        view->unitFlags[idx] |= UNIT_ACTION_STARTED;
        if (!Battle_IsSkillClashFor(idx, 1)) {
            char *t = ChaData_Text0(r);
            bool diff = strcmp(t, ChaData_Text1(r)) != 0;
            BattleHud_SetHelpText(view->hud, (const char *)(int)ChaData_Text1(r), (void *)diff);
        }
        view->side[idx].skillUsed[view->actionIdx] = 1;
        view->skillSide = idx;
    } else {
        int fl = view->unitFlags[idx];
        int cmd;
        int w = fl & UNIT_ACTION_GUARDS;
        bool go = false;
        if (w)
            go = true;
        else if (view->helpKinds[idx] == 0)
            go = true;
        if (go) {
            bool x;
            if (Fl(unit, 0x10) && !(fl & UNIT_ACTION_EVEN))
                x = true;
            else
                x = false;
            bool y = true;
            if (arg != 0)
                y = w == 0;
            cmd = view->side[idx].action;
            if (x && y && cmd == 8) {
                int e = idx == 0;
                int action = view->side[e].action;
                target = At(view->units, e);
                int actionTime = Battle_GetActionTime(action, (const unsigned int *)target->actionTimes);
                switch ((view->side[idx].chainPos - 1) % 3) {
                case 1:
                    view->unitFlags[idx] |= UNIT_ACTION_GUARDS;
                    view->helpKinds[idx] = actionTime + 9;
                    break;
                case 2:
                    view->unitFlags[idx] |= UNIT_ACTION_GUARDS;
                    view->helpKinds[idx] = actionTime + 9;
                    break;
                }
                cmd = view->side[idx].action;
                view->side[idx].action = cmd;
            }
            res = Battle_SetUnitAction(view, idx, view->side[idx].action, 1, x, y);
        }
    }
    BattleHud *battleHud = view->hud;
    if (battleHud && battleHud->helpFrame < 0) {
        int who = -1;
        int part = -1;
        int on = 0;
        if (view->f458) {
            who = view->GetSkillSide();
            part = 0x1F400C9;
            on = 1;
        } else {
            who = view->GetSkillSide();
            part = 0x1F400C8;
        }
        if (who != -1 && part != -1) {
            HudHelp_Set((HudHelp *)&battleHud->helpFrame, on != 0, who, part);
            if (who == 0) {
                Layout_ShowPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_pc, 1);
                Layout_ShowPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_enm, 0);
                Layout_SetPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_pc, view->hud->helpPart);
            } else if (who == 1) {
                Layout_ShowPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_enm, 1);
                Layout_ShowPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_pc, 0);
                Layout_SetPartNamed((Layout *)&view->hud->helpLayout.mob, s_skl_name_enm, view->hud->helpPart);
            }
        }
    }
    return res;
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

static inline void StartDelayedAction(Battle *battle, int i, BattleUnit *unit, BattleUnit *foe)
{
    if (battle->helpKinds[i] < 2) {
        if (((Ar *)battle->actions)->At(battle->actionIdx) == 0xB ||
            ((Ar *)battle->actions)->At(battle->actionIdx) == 0xC) {
            Battle_StartUnitAction(battle, i, 0);
            battle->unitFlags[i] &= ~UNIT_ACTION_DELAYED;
            unit->condFlags |= UNIT_COND_ACTION_LANDS;
            BattleUnit_UpdateScript(unit);
            battle->unitFlags[i] |= UNIT_ACTION_STARTED;
        } else {
            BattleUnit_ClearEvents(foe, 0);
            Battle_StartUnitAction(battle, i, 0);
            battle->unitFlags[i] &= ~UNIT_ACTION_DELAYED;
            unit->condFlags |= UNIT_COND_ACTION_LANDS;
            BattleUnit_UpdateScript(unit);
            battle->unitFlags[i] |= UNIT_ACTION_STARTED;
        }
    }
}

static inline void StartCounterAction(Battle *battle, int i)
{
    battle->unitFlags[i] &= ~UNIT_ACTION_WAITS_FOR_FOE;
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    unit->condFlags |= UNIT_COND_ACTION_LANDS;
    if (Battle_StartUnitAction(battle, i, 0)) {
        int hitKind = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
        battle->side[i].skillUsed[battle->actionIdx] = 1;
        battle->side[i].chainCount++;
        battle->side[i].chainPos++;
        Battle_PrepareUnitHit(battle, i, hitKind, battle->side[i].chainPos);
        battle->logRequests[i].kind = 1;
        battle->logRequests[i].chain = 1;
        battle->logRequests[i].chainIndex = -1;
    } else
        battle->side[i].skillUsed[battle->actionIdx] = 1;
}

static inline void StartOrFinishAction(Battle *battle, int i, int fl, BattleUnit *unit)
{
    int e2;
    int e1 = fl & UNIT_ACTION_STARTED;
    if (!e1 && (e2 = fl & UNIT_ACTION_NONE, !e2) && battle->helpKinds[i] <= 0) {
        if (Battle_StartUnitAction(battle, i, 0)) {
            int hitKind = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
            Battle_PrepareUnitHit(battle, i, hitKind, battle->side[i].chainPos);
        }
    } else if ((fl & UNIT_ACTION_NONE) || (fl & UNIT_ACTION_STARTED)) {
        if (BattleUnit_IsActionDone(unit))
            battle->unitFlags[i] |= UNIT_ACTION_DONE;
    }
}

static inline void EndUnitActions(Battle *battle)
{
    battle->stateFlags &= ~BATTLE_STEP_UNIT_ACTIONS;
    battle->extraAttacker = -1;
    for (int j = 0; j < 2; j++)
        if (Battle_IsThirdInChain(battle, j)) {
            battle->extraAttacker = j;
            break;
        }
    int fieldSlot = BattleEffect_GetFieldSlot();
    if (battle->actionIdx + 1 >= 6 && (fieldSlot == 1 || fieldSlot == 2))
        battle->houguFieldTurns--;
}

static inline int CounterAttackAction(Battle *battle, int i)
{
    int action = 9;
    switch ((battle->side[i].chainPos - 1) % 3) {
    case 0:
        action = 9;
        break;
    case 1:
        action = 0xA;
        break;
    case 2:
        action = 0xB;
        break;
    }
    return action;
}

int Battle_UpdateUnitActions(Battle *battle)
{
    int result = 0;
    bool recoiled = 0;
    bool someoneDown = 0;
    for (int i = 0; i < 2; i++) {
        int flags = battle->unitFlags[i];
        if (flags & UNIT_ACTION_DONE)
            continue;
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        BattleUnit *foe = unit->foe;
        if (unit->stunTurns > 0) {
            battle->unitFlags[i] = flags | UNIT_ACTION_DONE;
            continue;
        }
        if (battle->helpKinds[i])
            battle->helpKinds[i]--;
        if (flags & UNIT_ACTION_IDLES) {
            if (battle->helpKinds[i] <= 0) {
                battle->unitFlags[i] = flags & ~UNIT_ACTION_IDLES;
                battle->unitFlags[i] |= UNIT_ACTION_DONE;
            }
        } else if (flags & UNIT_ACTION_DELAYED) {
            StartDelayedAction(battle, i, unit, foe);
        } else if (flags & UNIT_ACTION_RECOILS) {
            if (battle->helpKinds[i] <= 0) {
                battle->unitFlags[i] = flags & ~UNIT_ACTION_RECOILS;
                battle->unitFlags[i] |= UNIT_ACTION_DONE;
                recoiled = 1;
            }
        } else if (flags & UNIT_ACTION_WAITS_FOR_FOE) {
            if (BattleUnit_IsActionDone(foe)) {
                BattleHud_SetHelpText(battle->hud, 0, 0);
                if (!Battle_CheckDown(battle, 1)) {
                    StartCounterAction(battle, i);
                } else
                    someoneDown = true;
            }
        } else if (unit->reactFlags & UNIT_REACT_HIT)
            battle->unitFlags[i] = flags | UNIT_ACTION_DONE;
        else if (flags & UNIT_ACTION_GUARDS) {
            bool reacts = 0;
            if (!(flags & UNIT_ACTION_EVEN))
                if (!(flags & UNIT_ACTION_NO_COUNTER))
                    if (battle->helpKinds[i] == 8) {
                        reacts = 1;
                        BattleUnit_ShowDamageNumber(foe, 0xC, 0, 0, 0);
                        Kill(foe);
                        foe->condFlags &= ~UNIT_COND_ACTION_LANDS;
                    }
            if (battle->helpKinds[i] <= 0) {
                if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN)) {
                    if (battle->unitFlags[i] & UNIT_ACTION_NO_COUNTER)
                        battle->unitFlags[i] |= UNIT_ACTION_STARTED;
                    else if (!Battle_CheckDown(battle, 1)) {
                        int action = CounterAttackAction(battle, i);
                        Battle_SetUnitAction(battle, i, action, 1, 1, 1);
                        Battle_PrepareUnitHit(battle, i, 1, battle->side[i].chainPos);
                    } else
                        someoneDown = true;
                }
                battle->unitFlags[i] &= ~UNIT_ACTION_GUARDS;
            }
            if (reacts)
                BattleUnit_ReactToHit(unit);
        } else {
            StartOrFinishAction(battle, i, flags, unit);
        }
    }
    int finished = 0;
    BattleUnit *unit;
    if (!(battle->endFlags & BATTLE_ENDS_EVEN) && !(battle->endFlags & BATTLE_ENDS_BOTH_HIT))
        for (int i = 0; i < 2; i++)
            if ((battle->unitFlags[i] & UNIT_ACTION_DONE) && !BattleUnit_IsTurning(Battle_UnitAt(battle->units, i)) &&
                (unit = Battle_UnitAt(battle->units, i), !SetPos(unit->f128)))
                finished++;
    int ends = 0;
    if (finished >= 2 || someoneDown || battle->winFlags)
        ends = 1;
    if (ends) {
        BattleHud_SetHelpText(battle->hud, 0, 0);
        if (recoiled)
            GameCamera_StartKeyShot((GameCameraView *)g_Camera, Battle_UnitAt(battle->units, 0)->kind);
        if (!Battle_CheckDown(battle, 0)) {
            EndUnitActions(battle);
            if (Battle_HasRevive(battle)) {
                battle->stateFlags |= BATTLE_STEP_REVIVE;
                Battle_StartRevive(battle);
            } else if (battle->extraAttacker != -1)
                Battle_StartExtraAttack(battle);
            else if (Battle_HasFoeSkill10(battle)) {
                battle->stateFlags |= BATTLE_STEP_FOE_SKILL;
                Battle_StartFoeSkill10(battle);
            } else if (Battle_IsHouguFieldOver(battle)) {
                battle->stateFlags |= BATTLE_STEP_HOUGU_FIELD_END;
                Battle_StartHouguFieldEnd(battle);
            } else
                result = Battle_NextAction(battle);
        }
    }
    return result;
}

inline int StartSupportActionCC(BattleHud *self, int i)
{
    HudSlot *hudSlot = self->logSlots;
    return hudSlot[i].state;
}

inline bool On(Battle *battle)
{
    return (battle->stateFlags & BATTLE_STEP_SUPPORT) != 0;
}

inline ActionSource GetSupport(Battle *battle, int i)
{
    return battle->side[i].support;
}

void Battle_StartSupportAction(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        BattleUnit *unit = At(battle->units, i);
        if (unit) {
            if (i == 0)
                BattleUnit_Show(unit, 1, 4, 0);
            if (i >= 2 && i < 4)
                Battle_PlaceSupportUnit(battle, i);
            unit->hitCount = 0;
            unit->damageTotal = 0;
            unit->hitFlags = 0;
        }
    }
    BattleUnit *unit, *n2;
    for (int i = 0; i < 2; i++) {
        unit = At(battle->units, i);
        BattleUnit *master = unit->master;
        if (master) {
            int id = master->side;
            int other = i == 0;
            if (battle->side[i].supportAction == battle->actionIdx) {
                int done = 0;
                if (i == 1)
                    Battle_ClearExtraSkillAt(battle, battle->actionIdx);
                int c = battle->side[i].support.kind;
                if (c >= 0 && c < 2) {
                    if (c == 0 && i == 0)
                        Var_CountItemUse(1);
                    else if (c == 1 && i == 0)
                        Var_AddClamp(0x51, 1, 0, 0x98967F);
                    Battle_StartSupport(battle, id, battle->side[i].support);
                    if (battle->side[i].support.kind == 1 && SkillData_Get1A(battle->side[i].support.skill)) {
                        BattleHud *battleHud = battle->hud;
                        if (StartSupportActionCC(battleHud, other) != -1) {
                            battleHud->logSlots[other].kind = (-1);
                            battleHud->logSlots[other].time = 0;
                            battleHud->logSlots[other].state = 2;
                            Battle_SetChain(battle, 0);
                            battle->winFlags = 0;
                            battle->side[other].chainPos = 0;
                            battle->side[other].chainCount = 0;
                            battle->judgeResult = -1;
                        }
                    }
                    done = 1;
                    battle->side[i].support.kind = -1;
                }
                if (done) {
                    BattleUnit_Hold(At(battle->units, id), -1, 3, 0);
                    battle->supportSide = i;
                    break;
                }
            }
        }
    }
    BattleHud *battleHud = battle->hud;
    if (battleHud && battleHud->helpFrame < 0) {
        if (On(battle)) {
            int i = battle->supportSide;
            int part = -1;
            const ActionSource &source = GetSupport(battle, i);
            if (source.category >= 0 && source.item >= 0)
                part = 0x1F400CE;
            else if (source.skill >= 0)
                part = 0x1F400CA;
            if (i != -1 && part != -1) {
                int kind = 3;
                HudHelp_Set((HudHelp *)&battleHud->helpFrame, kind, i, part);
                if (i == 0) {
                    Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc, 1);
                    Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm, 0);
                    Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_pc, battle->hud->helpPart);
                } else if (i == 1) {
                    Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm, 1);
                    Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc, 0);
                    Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_enm, battle->hud->helpPart);
                }
            }
        }
    }
}

inline int Cc(BattleHud *battleHud, int i)
{
    HudSlot *hudSlot = battleHud->logSlots;
    return hudSlot[i].state;
}

inline int C0(BattleHud *battleHud, int i)
{
    HudSlot *hudSlot = battleHud->logSlots;
    return hudSlot[i].chain;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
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
                battleHud->logSlots[i].kind = -1;
                battleHud->logSlots[i].chain = -1;
                battleHud->logSlots[i].time = 0;
                battleHud->logSlots[i].state = -1;
                battleHud->logSlots[i].once = 0;
                Layout_SetFlags(&battleHud->helpLayout, g_LayoutHidden);
            } else
                battleHud->logSlots[i].once = 0;
        }
    }
    if (Battle_CheckDown(battle, 0))
        battle->resultFlags |= BATTLE_SIDE_IS_DOWN;
    if (next && battle->turnLimit > 0 && battle->turn >= battle->turnLimit) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            battle->resultFlags |= BATTLE_OUT_OF_TURNS;
        else {
            battle->resultFlags |= BATTLE_OUT_OF_TURNS;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    battle->stateFlags = 0;
    if (!next && Battle_HasSupportAction(battle)) {
        battle->stateFlags |= BATTLE_STEP_SUPPORT;
        Battle_StartSupportAction(battle);
    } else if (!next && Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
        battle->stateFlags |= BATTLE_STEP_EXTRA_SKILL;
        Battle_StartExtraSkill(battle);
    } else
        battle->stateFlags |= BATTLE_STEP_RESOLVE;
    battle->betweenActions = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            BattleHud *battleHud = battle->hud;
            if (Cc(battle->hud, i) != -1 && C0(battle->hud, i) != -1) {
                battleHud->logSlots[i].kind = -1;
                battleHud->logSlots[i].time = 0;
                battleHud->logSlots[i].state = 2;
            }
            for (int j = 0; j < 6; j++) {
                battle->side[i].lastCmds[j] = battle->side[i].cmd[j];
                battle->side[i].prevSkillUsed[j] = battle->side[i].skillUsed[j];
            }
        }
    }
    return res;
}

void Battle_StartSkill(Battle *battle, int index, int id)
{
    NewSkillParams params;
    BattleUnit_StartSkill(Battle_UnitAt(battle->units, index), id, params);
}

void Battle_StartSupport(Battle *battle, int index, ActionSource source)
{
    EmptyAction request;
    request.source = source;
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

inline void Rd(const BattleUnit *self, R *a)
{
    a->frame = self->skillHitFrame;
    a->source = (BattleUnit *)self->skillHitSource;
    a->sound = self->skillHitSound;
    a->bone = self->skillHitBone;
    a->effect = self->skillHitEffect;
    a->addsEffect = self->skillHitAddsEffect;
    a->action = self->skillHitAction;
    a->v.x = self->skillHitPosition.x;
    a->v.y = self->skillHitPosition.y;
    a->v.z = self->skillHitPosition.z;
    a->applies = self->skillHitApplies;
    a->mode = self->skillHitMode;
}

struct Rq {
    SkillParams a;
    Action b;

    Rq() {}

    Rq(SkillParams x, Action y) : a(x), b(y) {}
};

extern "C" {
void BattleUnit_ApplySkill(BattleUnit *, BattleUnit *, R, SkillParams *);
void BattleUnit_ApplySupport(BattleUnit *, BattleUnit *, R, Action *);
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
    BattleUnit *view = battleUnit;
    R r;
    Rd(view, &r);
    BattleUnit *unit = r.source;
    int id = unit->skill;
    Rq rq;
    rq.a = unit->params;
    rq.b = unit->support;
    int kind = -1, sub = -1;
    int mode = unit->pending;
    switch (mode) {
    case 1:
        kind = SkillData_Get0A(id);
        sub = SkillData_Get0C(id);
        break;
    case 2:
        Action_GetTargets(rq.b.source, &kind, &sub);
        break;
    }
    BattleUnit *target = 0;
    switch (kind) {
    case 0:
        target = unit;
        break;
    case 1:
        target = unit->foe;
        break;
    case 2:
        target = unit;
        break;
    }
    if (!target)
        return;
    for (int i = 0; i < 4; i++) {
        if (!Has(battle->units, i))
            continue;
        BattleUnit *partner = 0;
        bool done = false;
        if (sub == 0) {
            partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 0);
            if (kind == 2 && i == 0)
                target = unit->foe;
            else
                done = true;
        } else if (sub == 1) {
            partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 1);
            if (kind == 2 && i == 0)
                target = unit->foe;
            else
                done = true;
        } else if (sub == 2) {
            if (i == 0 || i == 2)
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 0);
            else if (i == 1 || i == 3) {
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 1);
                if (kind == 2 && i == 1)
                    target = unit->foe;
                else
                    done = true;
            }
        } else {
            if (i == 0)
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 0);
            else if (i == 1) {
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 1);
                target = unit->foe;
            } else if (i == 2)
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 0);
            else if (i == 3) {
                partner = (BattleUnit *)BattleUnit_GetMasterOrServant(target, 1);
                done = true;
            }
        }
        if (partner) {
            if (Any(partner)) {
                rq.b.preview = 1;
                rq.a.preview = 1;
            }
            if (mode == 1)
                BattleUnit_ApplySkill(unit, partner, r, &rq.a);
            else {
                R x, y;
                R *px = &x, *py = &y;
                BattleUnit_ApplySupport(unit, partner, r, &rq.b);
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
    if (Chara_GetKind(unit->actor) == 1 && !CharaId_IsSilentServant(unit->kind))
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
    if (battle->flags & BATTLE_AUTO) {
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
    if (!battle || (battle->flags & BATTLE_AUTO))
        return 0;
    r = 0;
    if (Battle_GetInfoRank(battle, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1))
        r = 1;
    return r;
}

int Battle_IsHouguComing(void)
{
    Battle *battle = Battle_Get();
    int r;
    BattleUnit *bSide;
    if (!battle || (battle->flags & BATTLE_AUTO))
        return 0;
    bSide = ((BattleUnit *)battle->units);
    r = 0;
    if (bSide->foe->kind == 0x27 && battle->turn == 9)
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

unsigned char Battle_PlayerCanUseHougu(Battle *battle)
{
    int r;
    g_PlayerHouguStarted = 0;
    r = 0;
    if (battle->flags & BATTLE_UNLOCKS_HOUGU) {
        BattleUnit **units = battle->units;
        if (Chara_GetSkill(units[0]->actor, 10, 1, 0) != -1)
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
        Battle_Finish((Battle *)(int)battle);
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
        Rng random;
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
    BattleUnit_SetState(units[0], 0, 0);
    BattleUnit_SetState(units[1], 0, 0);
    Vec3W *base = (Vec3W *)g_BattleBasePositions;
    *(Vec3W *)&units[0]->position = base[0];
    *(Vec3W *)&units[1]->position = base[1];
    BattleUnit_Show(units[0], 1, 0, 0);
    BattleUnit_Show(units[0], 1, 3, 0);
}

void Battle_StartReturn(Battle *battle)
{
    GameCamera_SetMode(g_Camera, 5, 0);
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

void Battle_StartPlayerHougu(Battle *battle)
{
    Var_AddClamp(VAR_HOUGU_USED, 1, 0, 0x98967F);
    Battle_StartSkill(battle, 0, Chara_GetSkill(SideUnits(battle)[0]->actor, 0xA, 1, 0));
}

inline void Bar(BattleHud *battleHud, bool k, int i, int p)
{
    HudHelp_Set((HudHelp *)&battleHud->helpFrame, k, i, p);
}

inline void Bar(BattleHud *battleHud, int i, int p)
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
        BattleHud_SetHelpText(battle->hud, (const char *)(int)ChaData_Text1(id), (void *)diff);
    }
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *unit = units[0];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    unit = units[1];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    BattleHud *hud = battle->hud;
    if (hud && hud->helpFrame < 0) {
        int kind = battle->skillSide;
        bool on = 1;
        HudHelp_Set((HudHelp *)&hud->helpFrame, on, kind, 0x1F400C9);
        if (kind == 0) {
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc_2, 1);
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm_2, 0);
            Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_pc_2, battle->hud->helpPart);
        } else if (kind == 1) {
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm_2, 1);
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc_2, 0);
            Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_enm_2, battle->hud->helpPart);
        }
    }
}

bool Battle_HasExtraSkillAt(Battle *battle, int n)
{
    int k = Battle_UnitAt(battle->units, 1)->kind;
    bool r = false;
    if (n > 0 && k == 0x29) {
        BattleUnit *unit = Battle_UnitAt(battle->units, 0);
        if (unit && (unsigned char)((unit->ailmentFlags & 0x40) != 0) && (battle->extraSkillFlags & (1 << n)))
            r = true;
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

int Battle_SetUnitAction(Battle *battle, int i, int kind, bool effect, bool now, bool mark)
{
    bool ok = true;
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    int r = 0;
    if (BattleState_IsSameLoop(unit->state, kind))
        ok = false;
    if (ok) {
        BattleUnit_StartAction(unit, kind);
        BattleUnit_UpdateScript(unit);
    }
    if (mark)
        battle->unitFlags[i] |= UNIT_ACTION_STARTED;
    if (effect) {
        if (now)
            r = 1;
        else if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN))
            List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    }
    if (kind == 8)
        unit->reactFlags |= UNIT_REACT_GUARD;
    if ((battle->unitFlags[i] & UNIT_ACTION_EVEN) || (battle->unitFlags[i] & UNIT_ACTION_BOTH_HIT) ||
        unit->HasCond(UNIT_COND_FOE_GUARDS)) {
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
        if (!unit->HasCond(UNIT_COND_FOE_GUARDS))
            List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    }
    return r;
}

void Battle_SelectUnitAction(Battle *battle, int i, unsigned char c, unsigned char d)
{
    int o = 0;
    int turn, cmd;
    if (d) {
        Battle_SetChain(battle, 0);
        turn = battle->side[i].chainCount;
        cmd = battle->side[i].cmd[battle->actionIdx];
    } else {
        Battle_IncChain(battle);
        turn = battle->side[i].chainCount;
        cmd = battle->side[i].cmd[battle->actionIdx];
    }
    o = i == 0;
    battle->side[i].action = Battle_GetUnitActionForCmd(battle, i, cmd, turn % 3);
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    if (unit)
        unit->condFlags |= UNIT_COND_ACTION_LANDS;
    if (c) {
        battle->side[o].action = Battle_GetUnitActionForCmd(battle, o, battle->side[o].cmd[battle->actionIdx], 0);
    } else {
        int r = Battle_GetUnitActionForCmd(battle, o, battle->side[o].cmd[battle->actionIdx], 0);
        if (battle->side[i].action == 8) {
            if (r == 8) {
                battle->unitFlags[o] |= UNIT_ACTION_NONE;
                battle->unitFlags[o] |= UNIT_ACTION_DONE;
            } else {
                battle->side[o].action = r;
                BattleUnit *unit = Battle_UnitAt(battle->units, o);
                unit->condFlags |= UNIT_COND_ACTION_LANDS;
                unit->condFlags |= UNIT_COND_FOE_GUARDS;
            }
        } else {
            battle->unitFlags[o] |= UNIT_ACTION_NONE;
            battle->unitFlags[o] |= UNIT_ACTION_DONE;
        }
    }
}

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *result = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, result, k);
    Copy(o, r);
}

inline void AddTo(Pos3W &a, const Pos3W &b)
{
    Pos3W n;
    Pos3W *position = &n;
    Add(n, a, b);
    a = n;
}

inline void Rot(Pos3W &q, const Pos3W &a, float k, Pos3W &n)
{
    Pos3W *work = &q;
    Normalize(n, a);
    Vec3_RotateY((Vec3 *)work, (Vec3 *)&n, k);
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

void Battle_PlaceSupportUnit(Battle *battle, int slot)
{
    if (slot < 2 || slot >= 4)
        return;
    BattleUnit *unit = Battle_UnitAt(battle->units, slot);
    if (!unit)
        return;
    BattleUnit *baseUnit = unit->servant;
    if (!baseUnit)
        return;

    UnitPosition reference, position, offset, delta;
    UnitPosition *referencePos = &reference;
    UnitPosition *basePos = &position;
    position.x = baseUnit->position.x;
    position.y = baseUnit->position.y;
    position.z = baseUnit->position.z;
    UnitPosition *difference = &delta;
    BattleUnit *referenceUnit = baseUnit->foe;
    reference.x = referenceUnit->position.x;
    reference.y = referenceUnit->position.y;
    reference.z = referenceUnit->position.z;
    Vfpu_Vec3Sub(difference, referencePos, basePos);

    offset.x = delta.x;
    offset.y = delta.y;
    offset.z = delta.z;
    Pos3W *direction = (Pos3W *)&offset, *place = (Pos3W *)&position;
    bool side = slot == 3;
    Battle_OffsetSupportPos(battle, direction, place, side, 1);
    Unit_Position(unit) = position;
    BattleUnit_SetTurnTarget(unit, 1, 1);
    Actor *actor = unit->actor;
    if (actor) {
        LookAt_ClearPendingFlag1(&actor->motion);
        unit->ready = 1;
    }
    BattleUnit_Update(unit);
}

bool Battle_CanUseHougu(int i)
{
    Battle *battle = (Battle_Get());
    if (!battle)
        return 0;
    bool r = 1;
    if (i == 0) {
        BattleUnit *unit = battle->unitArray.At(i);
        if (!unit)
            r = 0;
        else {
            int turn = battle->turn + 1;
            bool lock = battle->HasFlags(0x80) || battle->HasFlags(0x100);
            BattleSide *side = battle->side;
            int busy = (i + side)->houguCount != 0;
            bool idle = !(unit->houguUses | busy);
            BattleUnitArray &unitArray = battle->unitArray;
            BattleUnit *enemy = unitArray.u[1];

            switch (unit->kind) {
            case 0x11:
                if (enemy->kind == 0x97)
                    r = idle;
                else
                    r = (turn > 3 && idle) ? !lock : 0;
                break;
            case 0x12:
                if (enemy->kind == 0x97)
                    r = idle;
                else
                    r = (unit->chargeLevel > 5 && unit->chargeLevel != 10 && !busy && idle) ? !lock : 0;
                break;
            case 0x13:
                if (enemy->kind == 0x97)
                    r = idle;
                else
                    r = ((int)unit->uses > 8 && !busy && idle) ? !lock : 0;
                break;
            case 0x14:
                bool q = idle;
                if (enemy->kind != 0x97) {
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

inline bool Any(const int *u, int f)
{
    const int (*p)[3] = (const int (*)[3])u;
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt(p, i, f))
            n++;
    return n > 0;
}

static inline void FailSkill(Battle *battle, int i, unsigned char *usable)
{
    usable[i] = 0;
    battle->unitFlags[i] |= UNIT_ACTION_NONE;
}

#define CHOSEN_SKILL(skill)                                                                                            \
    if (m == 0x1F) {                                                                                                   \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, 0xA, f, 0);                                                                \
    } else {                                                                                                           \
        int skillSlot = BattleAction_GetSkillSlot(m);                                                                  \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, skillSlot, f, 0);                                                          \
    }

#define CHOSEN_SKILL(skill)                                                                                            \
    if (m == 0x1F) {                                                                                                   \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, 0xA, f, 0);                                                                \
    } else {                                                                                                           \
        int skillSlot = BattleAction_GetSkillSlot(m);                                                                  \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, skillSlot, f, 0);                                                          \
    }

int Battle_JudgeSkills(Battle *battle, int *act, int slot, unsigned char *out)
{
    int res = -1;
    if (BattleCmd_IsSkill(act[0]) && BattleCmd_IsSkill(act[1])) {
        unsigned char ok[2];
        int sk[2];
        float pw[2];
        for (int i = 0; i < 2; i++) {
            ok[i] = 0;
            sk[i] = -1;
            pw[i] = 0.0f;
            BattleUnit *unit;
            int m = Battle_GetUnitActionForCmd(battle, i, act[i], 0);
            int f = 0;
            if (i == 1 || (unit = Battle_UnitAt(battle->units, i), Any(((int *)&unit->effects), 0x1B)))
                f = 1;
            CHOSEN_SKILL(sk[i])
            if (sk[i] != -1) {
                ok[i] = BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), sk[i], slot);
                if (ok[i]) {
                    unit = Battle_UnitAt(battle->units, i);
                    pw[i] = (float)(Chara_GetAgility((Actor *)((int)unit->actor)) * SkillData_Get1C(sk[i])) / 100.0f;
                } else
                    sk[i] = -1;
            }
        }
        if (sk[0] == 0x24 || sk[1] == 0x24) {
            for (int i = 0; i < 2; i++) {
                if (sk[i] == 0x24) {
                    int o = sk[i ? 0 : 1];
                    if (o == 0x196) {
                        res = i == 0 ? 0xB : 0xC;
                        break;
                    } else if (o == 0x157) {
                        FailSkill(battle, i, ok);
                    } else if (SkillData_Get1A(o)) {
                        res = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        FailSkill(battle, i, ok);
                    }
                }
            }
            if (res != -1)
                return res;
        }
        if (sk[0] == 0x157 || sk[1] == 0x157) {
            for (int i = 0; i < 2; i++) {
                if (sk[i] == 0x157) {
                    int o = sk[i ? 0 : 1];
                    if (o == 0x24) {
                        FailSkill(battle, i, ok);
                    } else if (o == 0x190 || o == 0x1AB) {
                        FailSkill(battle, i, ok);
                    } else if (SkillData_Get1A(o)) {
                        res = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        FailSkill(battle, i, ok);
                    }
                }
            }
            if (res != -1)
                return res;
        }
        if (ok[0]) {
            res = !ok[1] ? 5 : sk[0] == 0x2C ? 3 : sk[1] == 0x2C ? 4 : pw[0] < pw[1] ? 4 : 3;
        } else
            res = ok[1] ? 6 : -1;
    } else if (BattleCmd_IsSkill(act[0]) || BattleCmd_IsSkill(act[1])) {
        for (int i = 0; i < 2; i++) {
            if (BattleCmd_IsSkill(act[i])) {
                BattleUnit *unit;
                const int *pf;
                int m = Battle_GetUnitActionForCmd(battle, i, act[i], 0);
                int f = 0;
                if (i == 1 || (unit = Battle_UnitAt(battle->units, i), pf = ((int *)&unit->effects), Any(pf, 0x1B)))
                    f = 1;
                int k;
                CHOSEN_SKILL(k)
                if (k != -1) {
                    if (k == 0x24 || k == 0x97 || k == 0x157) {
                        if (((act[i ? 0 : 1]) == 2 || (act[i ? 0 : 1]) == 3) &&
                            BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), k, slot))
                            return i == 0 ? 7 : 8;
                        battle->unitFlags[i] |= UNIT_ACTION_NONE;
                        *out = 1;
                        return -1;
                    }
                    if (BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), k, slot)) {
                        res = SkillData_Get1A(k) == 1 ? (i == 0 ? 5 : 6) : (i == 0 ? 3 : 4);
                    } else {
                        *out = 1;
                        res = -1;
                    }
                }
            }
        }
    }
    return res;
}

#undef CHOSEN_SKILL

#undef CHOSEN_SKILL

inline int ActionAt(const int *actions, int i)
{
    return actions[i];
}

inline bool Has(int f, int m)
{
    return (f & m) != 0;
}

static inline void ShowRequestedLog(Battle *battle, int i, int o)
{
    if (battle->logRequests[i].kind != 0 && !(battle->unitFlags[o] & UNIT_ACTION_GUARDS)) {
        BattleHud_SetLog(battle->hud, i, 0);
        if (battle->logRequests[i].kind == 1) {
            battle->hud->ShowChain(i, battle->logRequests[i].chain);
        } else if (battle->logRequests[i].kind == 2) {
            battle->hud->ShowNextChain(i, battle->logRequests[i].chain, battle->logRequests[i].chainIndex);
        } else if (battle->logRequests[i].kind == 3) {
            battle->hud->CloseChain(i);
        }
        if (battle->logRequests[o].kind == 3) {
            battle->hud->CloseChain(o);
            battle->logRequests[o].kind = 0;
        }
        battle->logRequests[i].kind = 0;
    } else if (battle->stateFlags & (BATTLE_STEP_EXTRA_ATTACK | BATTLE_STEP_SECOND_EXTRA_ATTACK)) {
        if (battle->logRequests[i].kind == 0) {
            BattleHud_SetLog(battle->hud, i, 1);
            battle->hud->ShowChainOnce(i, battle->logRequests[i].chain);
        }
        battle->logRequests[i].kind = 0;
    }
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
        BattleUnit *unit = battle->unitArray.At(i);
        BattleUnit *foe = unit->foe;
        if (unit) {
            if (BattleUnit_TakeHit(unit)) {
                bool m = false;
                if (ActionAt(battle->actions, battle->actionIdx) == 7 ||
                    ActionAt(battle->actions, battle->actionIdx) == 8)
                    m = true;
                else if (battle->stateFlags & BATTLE_STEP_UNIT_ACTIONS) {
                    if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN)) {
                        UnitHit hit = *(UnitHit *)&unit->hitDamage;
                        id[i] = BattleUnit_ApplyHit(foe, hit, Has(battle->unitFlags[i], UNIT_ACTION_BOTH_HIT));
                        b[i] = 1;
                    } else if (i == 0) {
                        BattleUnit_CreateEffect(unit, 0x1008000, 8, 0x60, 0, 0);
                        List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
                        List_ClearNoFail_0899EFF8((ListHead *)&foe->pendingEntries);
                        battle->unitFlags[0] |= UNIT_ACTION_RECOILS;
                        battle->unitFlags[1] |= UNIT_ACTION_RECOILS;
                        battle->helpKinds[1] = 2;
                        battle->helpKinds[0] = 2;
                    }
                } else {
                    UnitHit hit = *(UnitHit *)&unit->hitDamage;
                    id[i] = BattleUnit_ApplyHit(foe, hit, Has(battle->unitFlags[i], UNIT_ACTION_BOTH_HIT));
                    UnitHit x, y;
                    UnitHit *px = &x, *py = &y;
                    b[i] = 1;
                }
                if (Has(unit->condFlags, UNIT_COND_FOE_GUARDS) && !m) {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
                    b[i] = 0;
                }
                if ((battle->unitFlags[i] & UNIT_ACTION_EVEN) && !m) {
                    battle->endFlags |= BATTLE_ENDS_EVEN;
                    battle->endDelay = g_Battle->camera->evenView.endDelay;
                } else if ((battle->unitFlags[i] & UNIT_ACTION_BOTH_HIT) && !m) {
                    battle->endFlags |= BATTLE_ENDS_BOTH_HIT;
                    battle->endDelay = g_Battle->camera->finishView.endDelay;
                }
                if (!m) {
                    if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN) && !(battle->unitFlags[i] & UNIT_ACTION_BOTH_HIT)) {
                        unit->CountHit();
                        foe->hitCount = 0;
                        foe->damageTotal = 0;
                        foe->hitFlags = 0;
                    } else {
                        if (unit->hitCount == 0)
                            unit->hitCount = 1;
                    }
                }
                ShowRequestedLog(battle, i, o);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = battle->unitArray.At(i);
        BattleUnit *foe = unit->foe;
        if (unit) {
            if (b[i]) {
                if (id[i] != -1) {
                    BattleUnit_StartAction(foe, id[i]);
                    BattleUnit_UpdateScript(foe);
                }
                bool x = Has(battle->unitFlags[i], UNIT_ACTION_BOTH_HIT),
                     y = Has(unit->condFlags, UNIT_COND_FOE_GUARDS);
                int z = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
                BattleUnit_PrepareHit(unit, x, y, z, battle->side[i].chainCount);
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
