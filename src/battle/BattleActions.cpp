#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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
extern const char s_skl_name_pc_2[UNSIZED], s_skl_name_enm_2[UNSIZED], s_skl_name_pc[UNSIZED], s_skl_name_enm[UNSIZED];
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
        Battle_Finish((Battle *)(Addr)battle);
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

inline BattleUnit *At(REF(BattleUnit) * u, int i)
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
    Addr foe = ((Addr)unit->foe);
    int count = ++battle->side[battle->extraAttacker].extraAttackCount;
    if (count == 1) {
        battle->stateFlags |= BATTLE_STEP_EXTRA_ATTACK;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x12, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    } else if (count == 2) {
        battle->stateFlags |= BATTLE_STEP_SECOND_EXTRA_ATTACK;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x13, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    }
    BattleHud_ShowExtraAttack(battle->hud);
    int notCommon = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, notCommon, 0, 0x7F, 0x40);
    BattleHud *battleHud = battle->hud;
    battleHud->logLevel = 7;
    battleHud->logFrame = 0;
    battleHud->logId = 0;
    if (battle->extraAttacker == 0) {
        battle->hud->CloseChain(battle->extraAttacker, (battle->side[battle->extraAttacker].chainCount - 1) % 6 + 1);
    }
    Battle_PlayExtraAttackTalk(count, battle->extraAttacker, unit, (BattleUnit *)foe);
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
    REF(BattleUnit) *units = battle->units;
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
    REF(Battle) pointer;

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

inline REF(BattleUnit) * SideUnits(Battle *battle)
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
    REF(BattleUnit) *units = battle->units;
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
    int result = 0;
    int readyCount = 0;
    if (battle->revived[0] && battle->revived[1]) {
        if (!Sound_IsStreamPlaying(g_Sound, 1))
            readyCount = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            bool has = At(battle->units, i) != 0;
            if (has) {
                BattleUnit *unit = At(battle->units, i);
                if (unit->state == 6 && battle->revived[i]) {
                    if (BattleUnit_IsActionDone(unit)) {
                        BattleUnit_StartAction(unit, 7);
                        int hp = (int)((float)(Chara_GetMaxHp(unit->actor) * battle->reviveHpPercent[i]) / 100.0f);
                        BattleHud_ShowRecovery(g_Battle->hud, unit->side, hp, -1, 12, 0, 0, 0);
                        Chara_SetHp(unit->actor, hp);
                        HitEffectParams hit;
                        hit.sound = 100;
                        int bone = 0;
                        if (unit->kind == 0x16)
                            bone = 4;

                        hit.bone = bone;
                        hit.effect = 0x103401E;

                        BattleUnit_StartHitEffect(unit, hit);
                    }
                } else if (unit->state != 7)
                    readyCount++;
            } else
                readyCount++;
        }
    }
    if (readyCount >= 4) {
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
            result = Battle_NextAction(battle);
    }
    return result;
}

int Battle_HasFoeSkill10(void *unused)
{
    return 0;
}

void Battle_StartFoeSkill10(Battle *battle)
{
    g_FoeSkill10Used = 1;
    REF(BattleUnit) *units = battle->units;
    int id = Chara_GetSkill(units[1]->actor, 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        Addr diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud_SetHelpText(battle->hud, (const char *)(Addr)ChaData_Text1(id), (void *)diff);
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
    REF(void) *units = (REF(void) *)battle->units;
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

inline void StartShownSkill(Battle *battle, int skillId, bool isPlayer)
{
    if (skillId != -1) {
        Battle_StartSkill(g_Battle, isPlayer, skillId);
        Addr hasRuby = strcmp(ChaData_Text0(skillId), ChaData_Text1(skillId)) != 0;
        BattleHud *battleHud = battle->hud;
        BattleHud_SetHelpText(battleHud, (const char *)(Addr)ChaData_Text1(skillId), (void *)hasRuby);
        for (int i = 0; i < 2; i++) {
            if (battle->hud->GetSlot(i)->state != -1 && battle->hud->GetSlot(i)->chain != -1)
                battle->hud->CloseChain(i);
        }
    }
}

void Battle_StartExtraSkill(Battle *battle)
{
    int skillId = 0x161;
    StartShownSkill(battle, skillId, 1);
    REF(BattleUnit) *units = battle->units;
    BattleUnit_StartAction(units[0], 0);
    BattleUnit *unit = units[1];
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    Battle_SetChain(battle, 0);
    battle->winFlags = 0;
    battle->side[0].chainPos = 0;
    battle->side[0].chainCount = 0;
    battle->side[1].chainPos = 0;
    battle->side[1].chainCount = 0;
    if (battle->actionIdx == 0)
        battle->hud->ShowTurn(1, 0, 0);
    else
        battle->hud->ShowTurn(battle->actionIdx + 1, 0, 0);
    battle->timeFlags |= BATTLE_TURN_SHOWN;
    BattleHud *hud = battle->hud;
    if (hud && hud->helpFrame < 0) {
        int side = -1;
        int image = -1;
        if (battle->HasState(BATTLE_STEP_EXTRA_SKILL)) {
            side = 1;
            image = 0x1F400C8;
        }
        if (side != -1 && image != -1) {
            int length = 4;
            HudHelp_Set((HudHelp *)&hud->helpFrame, length, side, image);
            if (side == 0) {
                Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc, 1);
                Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm, 0);
                Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_pc, battle->hud->helpPart);
            } else if (side == 1) {
                Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm, 1);
                Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc, 0);
                Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_enm, battle->hud->helpPart);
            }
        }
    }
}

int Battle_UpdateExtraSkill(Battle *battle)
{
    REF(BattleUnit) *units = battle->units;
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

    int CheckedUnit(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        const HudTurn &p = logTurns[i];
        return p.id;
    }

    int LogStateAt(int i) const { return At(logTurns, i); }

    int CheckedUnitOf(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : logTurns[i].id; }

    void SetTurnLog(int i, int s)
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

inline bool HasBit(unsigned int flags, unsigned int bit)
{
    return (flags & bit) != 0;
}

struct Hv {
    REF(ResolveActionBattleHudView) v[256];
};

inline void SetTurnLog(Battle *battle, int i, int id)
{
    ResolveActionBattleHudView *battleHud = ((ResolveActionBattleHudView *)battle->hud);
    battleHud->logTurns[i].id = id;
    battleHud->logTurns[i].state = 0;
    battleHud->logTurns[i].time = 0;
}

inline unsigned char IsParalyzedAt(const BattleSide *battleSide, int side, int slot)
{
    return battleSide[side].paralyzed[slot];
}

inline void RequestLog(Battle *battle, int i, int kind, int chain, int chainIndex)
{
    battle->logRequests[i].kind = kind;
    battle->logRequests[i].chain = chain;
    battle->logRequests[i].chainIndex = chainIndex;
}

inline void PlayHudSe(int id, bool isCommon)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon, 0, 0x7F, 0x40);
}

inline void PlayCommonSe(int id)
{
    PlayHudSe(id, 1);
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

inline Addr ActionTimesOf(BattleUnitArray &units, int i)
{
    BattleUnit *unit = units.At(i);
    return unit->actionTimes;
}

inline int TimeOfAction(Battle *battle, BattleUnitArray &units, int i)
{
    return Battle_GetActionTime(battle->side[i].action, (const unsigned int *)ActionTimesOf(units, i));
}

inline void LogBlocked(Battle *battle, bool *done, int i, int id)
{
    done[i] = 1;
    {
        ResolveActionBattleHudView *battleHud = ((Hv *)battle)->v[0xF8];
        battleHud->logTurns[i].id = id;
        battleHud->logTurns[i].state = 0;
        battleHud->logTurns[i].time = 0;
    }
    PlayCommonSe(0x72);
}

inline BattleUnit *RawUnit(REF(BattleUnit) * u, int i)
{
    return u[i];
}

inline BattleUnit *CheckedUnit(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *RawUnitOf(BattleUnitArray &l, int i)
{
    return l.u[i];
}

inline BattleUnit *CheckedUnitOf(BattleUnitArray *units, int i)
{
    return units->At(i);
}

static inline void StoreTurnResults(Battle *battle, int winner)
{
    if (winner == 0) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (winner == 1) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~BATTLE_IS_PERFECT;
    } else if (winner == 2) {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
        battle->perfectFlags &= ~BATTLE_IS_PERFECT;
    } else if (winner == 3) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (winner == 4) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (winner == 5) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (winner == 6) {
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
        int other = i == 0;
        int time = TimeOfAction(battle, battle->unitArray, i),
            otherTime = TimeOfAction(battle, battle->unitArray, other);
        if (otherTime < time)
            battle->helpKinds[other] = time - otherTime;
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
        LogBlocked(battle, done, i, 2);
    else if (HasBit(unit->statusMask, UNIT_LOCKED_ATTACK) && BattleCmd_IsAttack((Addr)c))
        LogBlocked(battle, done, i, 3);
    else if ((unit->statusMask & UNIT_LOCKED_BREAK) && BattleCmd_IsBreak((Addr)c))
        LogBlocked(battle, done, i, 3);
    else if (HasBit(unit->statusMask, UNIT_LOCKED_GUARD) && BattleCmd_IsGuard((Addr)c))
        LogBlocked(battle, done, i, 3);
    else if (HasBit(unit->statusMask, UNIT_LOCKED_SKILL) && BattleCmd_IsSkill((Addr)c))
        LogBlocked(battle, done, i, 3);
    else if (HasBit(unit->ailmentFlags, AILMENT_PARALYSIS) && IsParalyzedAt(battle->side, i, battle->actionIdx))
        LogBlocked(battle, done, i, 4);
}

FORCE_INLINE void UpdateChains(Battle *battle, int winner)
{
    battle->stateFlags &= ~BATTLE_STEP_RESOLVE;
    int chained = 0;
    for (int i = 0; i < 2; i++) {
        int other = i == 0;
        if (winner == i && !(battle->unitFlags[i] & UNIT_ACTION_NO_COUNTER)) {
            int chain = battle->side[i].chainCount % 6 + 1;
            battle->side[i].chainPos = chain;
            int chainIndex = chain - 1;
            if (chain == 1) {
                RequestLog(battle, i, 1, chain, -1);
                chained = 1;
                if (((ResolveActionBattleHudView *)battle->hud)->Ge(other).state != -1 &&
                    ((ResolveActionBattleHudView *)battle->hud)->Ge(other).chain != -1)
                    RequestLog(battle, other, 3, -1, -1);
            } else if (chain >= 2) {
                battle->logRequests[i].kind = 2;
                battle->logRequests[i].chain = chain;
                chained = 1;
                battle->logRequests[i].chainIndex = chainIndex;
            }
            battle->side[i].skillUsed[battle->actionIdx] = 1;
            battle->side[i].chainCount++;
        } else {
            bool used = 0;
            if (winner == i)
                if (battle->unitFlags[i] & UNIT_ACTION_NO_COUNTER)
                    used = 1;
            battle->side[i].skillUsed[battle->actionIdx] = used;
            battle->side[i].chainPos = 0;
            battle->side[i].chainCount = 0;
        }
        if (((Hv *)battle)->v[0xF8]->LogStateAt(i) == -1) {
            if ((battle->unitFlags[i] & UNIT_ACTION_NONE) &&
                BattleCmd_IsSkill((battle->side[i].cmd[battle->actionIdx]))) {
                SetTurnLog(battle, i, 0);
                PlayCommonSe(0x72);
            }
            if (!battle->side[i].cmd[battle->actionIdx])
                SetTurnLog(battle, i, 1);
        }
    }
    if (!chained)
        for (int i = 0; i < 2; i++) {
            if (((ResolveActionBattleHudView *)battle->hud)->Ge(i).state != -1 &&
                ((ResolveActionBattleHudView *)battle->hud)->Ge(i).chain != -1) {
                if ((battle->side[0].action == 8 && battle->side[1].action != 0) || (winner >= 3 && winner < 7))
                    ((ResolveActionBattleHudView *)battle->hud)->Hit(i);
                else
                    RequestLog(battle, i, 3, -1, -1);
            }
        }
    StoreTurnResults(battle, winner);
    battle->actions[battle->actionIdx] = winner;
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
    BattleUnit_StartAction(RawUnit(battle->unitArray.u, 1), 0);
    BattleUnit_UpdateScript(RawUnit(battle->unitArray.u, 1));
    BattleUnit_Update(RawUnit(battle->unitArray.u, 1));
    if (ids[0] == 8)
        BattleUnit_StartAction(RawUnit(battle->unitArray.u, 0), 8);
    else {
        BattleUnit_StartAction(RawUnit(battle->unitArray.u, 0), 0);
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
        void *cmd = (void *)AS_POINTER(battle->side[i].cmd[battle->actionIdx]);
        CheckBlockedCmd(battle, done, i, unit, cmd);
        if (done[i]) {
            any = 1;
            StopBlockedUnit(battle, i, unit);
        }
    }
    return any;
}

void Battle_ResolveAction(Battle *battle)
{
    bool turnShown = (battle->timeFlags & BATTLE_TURN_SHOWN) != 0,
         archerUsedHougu = (battle->timeFlags & BATTLE_FOE_ARCHER_USED_HOUGU) != 0,
         chargeBroken = (battle->timeFlags & BATTLE_FOE_CHARGE_BROKEN) != 0,
         houguCounted = (battle->timeFlags & BATTLE_FOE_HOUGU_COUNTED) != 0;
    battle->timeFlags = 0;
    if (archerUsedHougu)
        battle->timeFlags |= BATTLE_FOE_ARCHER_USED_HOUGU;
    if (chargeBroken)
        battle->timeFlags |= BATTLE_FOE_CHARGE_BROKEN;
    if (houguCounted)
        battle->timeFlags |= BATTLE_FOE_HOUGU_COUNTED;
    battle->extraAttacker = -1;
    int actionResult = -1;
    if (battle->actionIdx == 0 && RawUnit(battle->unitArray.u, 0))
        GameCamera_StartKeyShot((GameCameraView *)g_Camera, RawUnit(battle->unitArray.u, 0)->kind);
    if (!turnShown) {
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
            actionResult = 2;
            battle->unitFlags[0] |= UNIT_ACTION_NONE;
            battle->unitFlags[1] |= UNIT_ACTION_NONE;
        } else
            for (int i = 0; i < 2; i++) {
                int other = i == 0;
                if (!done[i]) {
                    int id;
                    if (i == 0 && (battle->winFlags & BATTLE_PLAYER_WINS_NEXT)) {
                        Battle_SelectUnitAction(battle, 0, 0, 0);
                        actionResult = 0;
                        id = battle->side[i].action;
                    } else if (i == 1 && (battle->winFlags & BATTLE_FOE_WINS_NEXT)) {
                        Battle_SelectUnitAction(battle, 1, 0, 0);
                        actionResult = 1;
                        id = battle->side[i].action;
                    } else {
                        REF(void) cmds[2];
                        cmds[i] = (void *)AS_POINTER(battle->side[i].cmd[battle->actionIdx]);
                        cmds[other] = 0;
                        unsigned char clash = 0;
                        int result = Battle_JudgeSkills(battle, (int *)cmds, battle->actionIdx - 1, &clash);
                        if (result == -1)
                            result = Battle_JudgeCmds(battle, (int *)cmds);
                        if (result != -1) {
                            Battle_SelectUnitAction(battle, i, 0, 1);
                            actionResult = result;
                            id = battle->side[i].action;
                        } else {
                            actionResult = -1;
                            Miss(battle);
                            id = battle->side[i].action;
                        }
                    }
                    if (id == 8) {
                        battle->unitFlags[other] |= UNIT_ACTION_IDLES;
                        Draw(battle);
                    }
                }
            }
    } else if ((battle->winFlags & BATTLE_PLAYER_WINS_NEXT) || (battle->winFlags & BATTLE_FOE_WINS_NEXT)) {
        int winnerSide = 1;
        if (battle->winFlags & BATTLE_PLAYER_WINS_NEXT)
            winnerSide = 0;
        {
            int chain = 0;
            Battle_SelectUnitAction(battle, winnerSide, chain, 0);
        }
        actionResult = winnerSide != 0;
    } else {
        unsigned char failsNext = 0;
        if ((battle->winFlags & BATTLE_PLAYER_FAILS_NEXT) || (battle->winFlags & BATTLE_FOE_FAILS_NEXT))
            failsNext = 1;
        else
            Battle_SetChain(battle, 0);
        int ids[2];
        ids[1] = ids[0] = -1;
        unsigned char bothUp = 1;
        for (int i = 0; i < 2; i++) {
            int result = Battle_GetChain(battle);
            BattleUnit *unit = battle->unitArray.At(i);
            if (failsNext) {
                battle->chain = 0;
                result = battle->chain;
                int x = -1;
                if (unit)
                    x = unit->state;
                if (x != 4 && x != 0xC && x != 0xD)
                    result = 1;
            }
            ids[i] = battle->side[i].action =
                Battle_GetUnitActionForCmd(battle, i, (battle->side[i].cmd[battle->actionIdx]), result);
            if (!Battle_IsUnitUp(battle, i, battle->actionIdx)) {
                battle->unitFlags[i] |= UNIT_ACTION_NONE;
                if (bothUp)
                    bothUp = 0;
            }
        }
        int result = battle->judgeResult;
        if (bothUp) {
            if (result == -1) {
                REF(void) cmds[2];
                cmds[0] = (void *)AS_POINTER(battle->side[0].cmd[battle->actionIdx]);
                cmds[1] = (void *)AS_POINTER(battle->side[1].cmd[battle->actionIdx]);
                unsigned char clash = 0;
                result = Battle_JudgeSkills(battle, (int *)cmds, battle->actionIdx - 1, &clash);
                if (result == -1)
                    result = Battle_JudgeCmds(battle, (int *)cmds);
            }
        } else
            result = (battle->unitFlags[0] & UNIT_ACTION_NONE) != 0;
        int even = 0;
        actionResult = result;
        if (result == -1)
            Miss(battle);
        else if (result == 2) {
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
                int evenChance = 0x32;
                if (BattleAction_IsBreak(ids[0]) && BattleAction_IsBreak(ids[1]))
                    evenChance = 0x14;
                else if (BattleAction_IsGuard(ids[0]) && BattleAction_IsGuard(ids[1]))
                    evenChance = 0x21;
                if (evenChance >= roll)
                    even = 1;
                SetEvenOutcome(battle, even);
            }
        } else if (result == 3) {
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(RawUnit(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(RawUnit(battle->unitArray.u, 0));
            BattleUnit_Update(RawUnit(battle->unitArray.u, 0));
            if (ids[1] == 8)
                BattleUnit_StartAction(RawUnit(battle->unitArray.u, 1), 8);
            else {
                BattleUnit_StartAction(RawUnit(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= UNIT_ACTION_WAITS_FOR_FOE;
            }
        } else if (result == 5) {
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(RawUnit(battle->unitArray.u, 0), 0);
            BattleUnit_UpdateScript(RawUnit(battle->unitArray.u, 0));
            BattleUnit_Update(RawUnit(battle->unitArray.u, 0));
            if (ids[1] != 8) {
                BattleUnit_StartAction(RawUnit(battle->unitArray.u, 1), 0);
                battle->unitFlags[1] |= UNIT_ACTION_NONE;
                battle->unitFlags[1] |= UNIT_ACTION_DONE;
            }
        } else if (result == 4) {
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            LetFoeActFirst(battle, ids);
        } else if (result == 6) {
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            BattleUnit_StartAction(RawUnit(battle->unitArray.u, 1), 0);
            BattleUnit_UpdateScript(RawUnit(battle->unitArray.u, 1));
            BattleUnit_Update(RawUnit(battle->unitArray.u, 1));
            if (ids[0] != 8) {
                BattleUnit_StartAction(RawUnit(battle->unitArray.u, 0), 0);
                battle->unitFlags[0] |= UNIT_ACTION_NONE;
                battle->unitFlags[0] |= UNIT_ACTION_DONE;
            }
        } else if (result == 7) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = Battle_GetActionTime(
                battle->side[1].action, (const unsigned int *)AS_POINTER(RawUnit(battle->unitArray.u, 1)->actionTimes));
        } else if (result == 8) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[1] = Battle_GetActionTime(
                battle->side[0].action, (const unsigned int *)AS_POINTER(RawUnit(battle->unitArray.u, 0)->actionTimes));
        } else if (result == 9) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (result == 10) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[1] = 0x270F;
        } else if (result == 11) {
            battle->unitFlags[0] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[1]->condFlags |= UNIT_COND_ACTION_LANDS;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (result == 12) {
            battle->unitFlags[1] |= UNIT_ACTION_DELAYED;
            {
                BattleUnitArray &units = battle->unitArray;
                units.u[0]->condFlags |= UNIT_COND_ACTION_LANDS;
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
                int other = i == 0;
                if (bothUp) {
                    if (ids[i] == 8 || ids[other] == 8) {
                        if (ids[i] == 8 && i == result) {
                            if ((battle->unitFlags[other] & UNIT_ACTION_NONE) || ids[other] == -1 ||
                                BattleAction_IsSkill(ids[other]) || ids[other] == 0x1F || ids[other] == 0x20)
                                Draw(battle);
                            else {
                                battle->unitFlags[i] |= UNIT_ACTION_GUARDS;
                                battle->helpKinds[i] = TimeOfAction(battle, battle->unitArray, other) + 9;
                            }
                        } else if (ids[other] == 8 && i != result) {
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= UNIT_COND_ACTION_LANDS;
                            }
                            {
                                BattleUnit *unit = battle->unitArray.At(i);
                                unit->condFlags |= UNIT_COND_FOE_GUARDS;
                            }
                        }
                    } else if (result == 0 || result == 1) {
                        if (i != result) {
                            int a = TimeOfAction(battle, battle->unitArray, i),
                                b = TimeOfAction(battle, battle->unitArray, other);
                            int x = 0;
                            if (b >= a)
                                x = (int)((b + b - a) * 0.5f);
                            battle->helpKinds[i] = x;
                        }
                    }
                } else if (ids[i] == -1 || ids[other] == -1) {
                    if (ids[i] == 8 && ids[other] == -1)
                        Draw(battle);
                    else if (ids[i] == -1) {
                        battle->unitFlags[i] |= UNIT_ACTION_NONE;
                        battle->unitFlags[i] |= UNIT_ACTION_DONE;
                    }
                }
                int winnerSide = 0;
                if (i == result)
                    winnerSide = 1;
                if (winnerSide) {
                    BattleUnit *unit = battle->unitArray.At(i);
                    unit->condFlags |= UNIT_COND_ACTION_LANDS;
                }
            }
        if (failsNext)
            Battle_SetChain(battle, 0);
    }
    UpdateChains(battle, actionResult);
}

inline bool HasCondFlag(BattleUnit *unit, int m)
{
    return (unit->condFlags & m) != 0;
}

int Battle_StartUnitAction(Battle *battle, int side, int keepGuard)
{
    BattleUnit *unit = At(battle->units, side);
    int result = 0;
    BattleUnit *target;
    battle->skillSide = -1;
    battle->f458 = 0;
    if (BattleAction_IsSkill(battle->side[side].action) || battle->side[side].action == 0x1F) {
        battle->side[side].chainPos = 0;
        battle->side[side].chainCount = 0;
        Battle_SetChain(battle, 0);
        int skill;
        if (battle->side[side].action == 0x1F) {
            skill = Chara_GetSkill(unit->actor, 10, 1, 0);
            if (side == 0)
                Var_AddClamp(VAR_HOUGU_USED, 1, 0, 0x98967F);
            battle->f458 = 1;
        } else {
            int skillSlot = BattleAction_GetSkillSlot(battle->side[side].action);
            skill = Chara_GetSkill(unit->actor, skillSlot, 1, 0);
            if (side == 0)
                Var_AddClamp(VAR_SKILLS_USED, 1, 0, 0x98967F);
        }
        Battle_StartSkill(g_Battle, side, skill);
        battle->unitFlags[side] |= UNIT_ACTION_STARTED;
        if (!Battle_IsSkillClashFor(side, 1)) {
            char *text = ChaData_Text0(skill);
            bool differs = strcmp(text, ChaData_Text1(skill)) != 0;
            BattleHud_SetHelpText(battle->hud, (const char *)(Addr)ChaData_Text1(skill), (void *)differs);
        }
        battle->side[side].skillUsed[battle->actionIdx] = 1;
        battle->skillSide = side;
    } else {
        int flags = battle->unitFlags[side];
        int cmd;
        int guards = flags & UNIT_ACTION_GUARDS;
        bool ready = false;
        if (guards)
            ready = true;
        else if (battle->helpKinds[side] == 0)
            ready = true;
        if (ready) {
            bool lands;
            if (HasCondFlag(unit, 0x10) && !(flags & UNIT_ACTION_EVEN))
                lands = true;
            else
                lands = false;
            bool canGuard = true;
            if (keepGuard != 0)
                canGuard = guards == 0;
            cmd = battle->side[side].action;
            if (lands && canGuard && cmd == 8) {
                int other = side == 0;
                int action = battle->side[other].action;
                target = At(battle->units, other);
                int actionTime = Battle_GetActionTime(action, (const unsigned int *)AS_POINTER(target->actionTimes));
                switch ((battle->side[side].chainPos - 1) % 3) {
                case 1:
                    battle->unitFlags[side] |= UNIT_ACTION_GUARDS;
                    battle->helpKinds[side] = actionTime + 9;
                    break;
                case 2:
                    battle->unitFlags[side] |= UNIT_ACTION_GUARDS;
                    battle->helpKinds[side] = actionTime + 9;
                    break;
                }
                cmd = battle->side[side].action;
                battle->side[side].action = cmd;
            }
            result = Battle_SetUnitAction(battle, side, battle->side[side].action, 1, lands, canGuard);
        }
    }
    BattleHud *battleHud = battle->hud;
    if (battleHud && battleHud->helpFrame < 0) {
        int helpSide = -1;
        int part = -1;
        int isHougu = 0;
        if (battle->f458) {
            helpSide = battle->GetSkillSide();
            part = 0x1F400C9;
            isHougu = 1;
        } else {
            helpSide = battle->GetSkillSide();
            part = 0x1F400C8;
        }
        if (helpSide != -1 && part != -1) {
            HudHelp_Set((HudHelp *)&battleHud->helpFrame, isHougu != 0, helpSide, part);
            if (helpSide == 0) {
                Layout_ShowPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_pc, 1);
                Layout_ShowPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_enm, 0);
                Layout_SetPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_pc, battle->hud->helpPart);
            } else if (helpSide == 1) {
                Layout_ShowPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_enm, 1);
                Layout_ShowPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_pc, 0);
                Layout_SetPartNamed((Layout *)&battle->hud->helpLayout.mob, s_skl_name_enm, battle->hud->helpPart);
            }
        }
    }
    return result;
}

struct Ar {
    int v[11];

    int At(int i) const { return v[i]; }
};

inline void Kill(BattleUnit *unit)
{
    List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
    List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
    List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
    List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
    List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
    List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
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

static inline void StartOrFinishAction(Battle *battle, int i, int flags, BattleUnit *unit)
{
    int none;
    int started = flags & UNIT_ACTION_STARTED;
    if (!started && (none = flags & UNIT_ACTION_NONE, !none) && battle->helpKinds[i] <= 0) {
        if (Battle_StartUnitAction(battle, i, 0)) {
            int hitKind = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
            Battle_PrepareUnitHit(battle, i, hitKind, battle->side[i].chainPos);
        }
    } else if ((flags & UNIT_ACTION_NONE) || (flags & UNIT_ACTION_STARTED)) {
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

inline int StartSupportActionCC(BattleHud *hud, int i)
{
    HudSlot *hudSlot = hud->logSlots;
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

inline int LogStateOf(BattleHud *battleHud, int i)
{
    HudSlot *hudSlot = battleHud->logSlots;
    return hudSlot[i].state;
}

inline int LogChainOf(BattleHud *battleHud, int i)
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
    int result = 0;
    battle->actionIdx++;
    battle->actionCount++;
    int turnEnds = 0;
    if (battle->actionIdx >= 6) {
        result = turnEnds = 1;
        battle->turn++;
        g_FoeSkill10Used = 0;
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = At(battle->units, i);
        if (unit) {
            BattleUnit_TickEffects(unit, 0);
            if (turnEnds)
                BattleUnit_EndTurn(unit);
            unit->hitCount = 0;
            unit->damageTotal = 0;
            unit->hitFlags = 0;
            battle->side[i].startHp = Chara_GetHp(unit->actor);
        } else
            battle->side[i].startHp = 0;
        BattleHud *battleHud = Battle_GetHud();
        if (battleHud) {
            if (turnEnds) {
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
    if (turnEnds && battle->turnLimit > 0 && battle->turn >= battle->turnLimit) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            battle->resultFlags |= BATTLE_OUT_OF_TURNS;
        else {
            battle->resultFlags |= BATTLE_OUT_OF_TURNS;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    battle->stateFlags = 0;
    if (!turnEnds && Battle_HasSupportAction(battle)) {
        battle->stateFlags |= BATTLE_STEP_SUPPORT;
        Battle_StartSupportAction(battle);
    } else if (!turnEnds && Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
        battle->stateFlags |= BATTLE_STEP_EXTRA_SKILL;
        Battle_StartExtraSkill(battle);
    } else
        battle->stateFlags |= BATTLE_STEP_RESOLVE;
    battle->betweenActions = 0;
    if (turnEnds) {
        for (int i = 0; i < 2; i++) {
            BattleHud *battleHud = battle->hud;
            if (LogStateOf(battle->hud, i) != -1 && LogChainOf(battle->hud, i) != -1) {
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
    return result;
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
    REF(BattleUnit) *units = battle->units;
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
    REF(BattleUnit) source;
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

inline void ReadSkillHit(const BattleUnit *unit, R *hit)
{
    hit->frame = unit->skillHitFrame;
    hit->source = (BattleUnit *)AS_POINTER(unit->skillHitSource);
    hit->sound = unit->skillHitSound;
    hit->bone = unit->skillHitBone;
    hit->effect = unit->skillHitEffect;
    hit->addsEffect = unit->skillHitAddsEffect;
    hit->action = unit->skillHitAction;
    hit->v.x = unit->skillHitPosition.x;
    hit->v.y = unit->skillHitPosition.y;
    hit->v.z = unit->skillHitPosition.z;
    hit->applies = unit->skillHitApplies;
    hit->mode = unit->skillHitMode;
}

struct Rq {
    SkillParams a;
    Action b;

    Rq() {}

    Rq(SkillParams x, Action y) : a(x), b(y) {}
};

extern "C" {
#ifdef CCC_PORT
void BattleUnit_ApplySkill(BattleUnit *, BattleUnit *, R, SkillParams);
void BattleUnit_ApplySupport(BattleUnit *, BattleUnit *, R, Action);
#else
void BattleUnit_ApplySkill(BattleUnit *, BattleUnit *, R, SkillParams *);
void BattleUnit_ApplySupport(BattleUnit *, BattleUnit *, R, Action *);
#endif
}

#ifdef CCC_PORT
// The PSP hands a large structure over as a pointer to it, other machines copy it.
inline void BattleUnit_ApplySkill(BattleUnit *unit, BattleUnit *target, const R &hit, SkillParams *params)
{
    BattleUnit_ApplySkill(unit, target, hit, *params);
}

inline void BattleUnit_ApplySupport(BattleUnit *unit, BattleUnit *target, const R &hit, Action *action)
{
    BattleUnit_ApplySupport(unit, target, hit, *action);
}
#endif

inline bool Has(REF(BattleUnit) * u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline bool HasBit(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool HasEffect18(BattleUnit *unit)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasBit((const int (*)[3])unit->effects, i, 0x18))
            count++;
    return count > 0;
}

void Battle_ApplySkillHit(Battle *battle, BattleUnit *battleUnit)
{
    BattleUnit *view = battleUnit;
    R r;
    ReadSkillHit(view, &r);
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
            if (HasEffect18(partner)) {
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

bool Battle_IsSkillClashFor(int side, int caster)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return false;
    }

    int action = Battle_CurAction(battle);
    if (caster == 0) {
        if (action == 9 || action == 10) {
            if ((action == 9 && side == 0) || (action == 10 && side == 1)) {
                return true;
            }
        }
    } else if (caster == 1) {
        if (action == 11 || action == 12) {
            if ((action == 11 && side == 0) || (action == 12 && side == 1)) {
                return true;
            }
        }
    }
    return false;
}

int Battle_IsExtraAttackFor(int side)
{
    Battle *battle = Battle_Get();
    if (battle) {
        int *actions = battle->actions;
        int action = actions[battle->actionIdx];
        if (action == 7 || action == 8) {
            if ((action == 7 && side == 0) || (action == 8 && side == 1))
                return 1;
        }
    }
    return 0;
}

inline int MeetsHouguConds(BattleUnit *unit)
{
    int canUse = 0;
    if (Chara_GetKind(unit->actor) == 1 && !CharaId_IsSilentServant(unit->kind))
        canUse = UnitPattern_CheckConds(unit, unit->houguCond1, unit->houguJoin1, unit->houguCond2, unit->houguJoin2,
            unit->houguCond3, unit->houguValue1, unit->houguValue2, unit->houguValue3);
    return canUse & 0xFF;
}

inline int FoeCanUseHougu(Battle *battle, int i)
{
    unsigned char canUse = 0;
    BattleUnit *unit = At(battle->units, i);
    if (MeetsHouguConds(unit) && Battle_GetInfoRank(battle, i, 4, 1) >= 3)
        canUse = 1;
    return canUse & 0xFF;
}

inline int CanUseHougu(Battle *battle, int i)
{
    int result = 0;
    if (battle->flags & BATTLE_AUTO) {
    } else {
        int canUse;
        if (i == 0)
            canUse = Battle_CanUseHougu(i);
        else
            canUse = FoeCanUseHougu(battle, i);
        result = canUse;
    }
    return result;
}

int Battle_CanUnitUseHougu(int index)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return CanUseHougu(battle, index);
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
    REF(BattleUnit) *units = battle->units;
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
        REF(BattleUnit) *units = battle->units;
        if (Chara_GetSkill(units[0]->actor, 10, 1, 0) != -1)
            r = 1;
    }
    return r;
}

int Battle_UpdateFoeAction(Battle *battle)
{
    REF(BattleUnit) *units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1])) {
        r = 1;
        Battle_Finish((Battle *)(Addr)battle);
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
    REF(BattleUnit) *units = battle->units;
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
    REF(BattleUnit) *units = battle->units;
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
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = battle->unitArray.At(i);
        battle->helpKinds[i] = 0;
        if (!battle->helpKinds[i]) {
            BattleUnit_StartAction(unit, 2);
            unit->speed = 4.0f;
            unit->frames = 10;
        }
    }
}

struct TimerView {
    char pad[0x338];
    int timer;
};

int Battle_UpdateReturn(Battle *battle)
{
    int i = 0;
    REF(BattleUnit) *units = battle->units;
    UAddr cursor = (UAddr)battle;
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

inline void SetHelpBar(BattleHud *battleHud, bool k, int i, int p)
{
    HudHelp_Set((HudHelp *)&battleHud->helpFrame, k, i, p);
}

inline void SetHelpBar(BattleHud *battleHud, int i, int p)
{
    HudHelp_Set((HudHelp *)&battleHud->helpFrame, 1, i, p);
}

void Battle_StartFoeHougu(Battle *battle)
{
    REF(BattleUnit) *units = battle->units;
    int skillId = Chara_GetSkill(units[1]->actor, 10, 1, 0);
    if (skillId != -1) {
        Battle_StartSkill(g_Battle, 1, skillId);
        Addr hasRuby = 0 != strcmp(ChaData_Text0(skillId), ChaData_Text1(skillId));
        BattleHud_SetHelpText(battle->hud, (const char *)(Addr)ChaData_Text1(skillId), (void *)hasRuby);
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
        int side = battle->skillSide;
        bool isShown = 1;
        HudHelp_Set((HudHelp *)&hud->helpFrame, isShown, side, 0x1F400C9);
        if (side == 0) {
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_pc_2, 1);
            Layout_ShowPartNamed(&battle->hud->helpLayout, s_skl_name_enm_2, 0);
            Layout_SetPartNamed(&battle->hud->helpLayout, s_skl_name_pc_2, battle->hud->helpPart);
        } else if (side == 1) {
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

int Battle_SetUnitAction(Battle *battle, int i, int kind, bool hasHit, bool now, bool mark)
{
    bool ok = true;
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    int result = 0;
    if (BattleState_IsSameLoop(unit->state, kind))
        ok = false;
    if (ok) {
        BattleUnit_StartAction(unit, kind);
        BattleUnit_UpdateScript(unit);
    }
    if (mark)
        battle->unitFlags[i] |= UNIT_ACTION_STARTED;
    if (hasHit) {
        if (now)
            result = 1;
        else if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN))
            List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    }
    if (kind == 8)
        unit->reactFlags |= UNIT_REACT_GUARD;
    if ((battle->unitFlags[i] & UNIT_ACTION_EVEN) || (battle->unitFlags[i] & UNIT_ACTION_BOTH_HIT) ||
        unit->HasCond(UNIT_COND_FOE_GUARDS)) {
        List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
        List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
        List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
        List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
        List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
        List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
        List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
        List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
        List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
        List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
        List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
        List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
        List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
        List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
        List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
        List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
        List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
        List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
        if (!unit->HasCond(UNIT_COND_FOE_GUARDS))
            List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    }
    return result;
}

void Battle_SelectUnitAction(Battle *battle, int i, unsigned char foeActs, unsigned char resetsChain)
{
    int other = 0;
    int turn, cmd;
    if (resetsChain) {
        Battle_SetChain(battle, 0);
        turn = battle->side[i].chainCount;
        cmd = battle->side[i].cmd[battle->actionIdx];
    } else {
        Battle_IncChain(battle);
        turn = battle->side[i].chainCount;
        cmd = battle->side[i].cmd[battle->actionIdx];
    }
    other = i == 0;
    battle->side[i].action = Battle_GetUnitActionForCmd(battle, i, cmd, turn % 3);
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    if (unit)
        unit->condFlags |= UNIT_COND_ACTION_LANDS;
    if (foeActs) {
        battle->side[other].action =
            Battle_GetUnitActionForCmd(battle, other, battle->side[other].cmd[battle->actionIdx], 0);
    } else {
        int foeAction = Battle_GetUnitActionForCmd(battle, other, battle->side[other].cmd[battle->actionIdx], 0);
        if (battle->side[i].action == 8) {
            if (foeAction == 8) {
                battle->unitFlags[other] |= UNIT_ACTION_NONE;
                battle->unitFlags[other] |= UNIT_ACTION_DONE;
            } else {
                battle->side[other].action = foeAction;
                BattleUnit *unit = Battle_UnitAt(battle->units, other);
                unit->condFlags |= UNIT_COND_ACTION_LANDS;
                unit->condFlags |= UNIT_COND_FOE_GUARDS;
            }
        } else {
            battle->unitFlags[other] |= UNIT_ACTION_NONE;
            battle->unitFlags[other] |= UNIT_ACTION_DONE;
        }
    }
}

inline void ScaleTo(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *result = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, result, k);
    Copy(o, r);
}

inline void AddTo(Pos3W &a, const Pos3W &b)
{
    Pos3W sum;
    Pos3W *position = &sum;
    Add(sum, a, b);
    a = sum;
}

inline void RotateDir(Pos3W &out, const Pos3W &dir, float angle, Pos3W &unitDir)
{
    Pos3W *work = &out;
    Normalize(unitDir, dir);
    Vec3_RotateY((Vec3 *)work, (Vec3 *)&unitDir, angle);
}

void Battle_OffsetSupportPos(Battle *battle, Pos3W *dir, Pos3W *pos, bool isFoe, int isFar)
{
    float sideStep = 0.4f, forwardStep;
    if (!isFar)
        forwardStep = -1.0f;
    else
        forwardStep = -4.7f;
    if (isFoe && At(battle->units, 1)) {
        if (At(battle->units, 1)->kind == CHARA_KIARA) {
            sideStep = 1.0f;
            forwardStep = -1.0f;
        }
    } else if (!isFoe && At(battle->units, 0)) {
        if (At(battle->units, 0)->kind == CHARA_ARCHER || At(battle->units, 0)->kind == CHARA_GILGAMESH) {
            if (!isFar)
                forwardStep = -1.3f;
        }
    }
    if (!isFar) {
        Pos3W step, unitDir;
        if (isFoe) {
            Pos3W step, sideDir, unitDir;
            RotateDir(sideDir, *dir, 1.57079637f, unitDir);
            ScaleTo(step, sideDir, sideStep);
            AddTo(*pos, step);
        } else {
            Pos3W step, sideDir, unitDir;
            RotateDir(sideDir, *dir, -1.57079637f, unitDir);
            ScaleTo(step, sideDir, sideStep);
            AddTo(*pos, step);
        }
        Normalize(unitDir, *dir);
        ScaleTo(step, unitDir, forwardStep);
        AddTo(*pos, step);
    } else {
        Pos3W step, unitDir;
        if (isFoe) {
            Pos3W step, sideDir, unitDir;
            RotateDir(sideDir, *dir, 1.57079637f, unitDir);
            ScaleTo(step, sideDir, sideStep);
            AddTo(*pos, step);
        } else {
            Pos3W step, sideDir, unitDir;
            RotateDir(sideDir, *dir, -1.57079637f, unitDir);
            ScaleTo(step, sideDir, sideStep);
            AddTo(*pos, step);
        }
        Normalize(unitDir, *dir);
        ScaleTo(step, unitDir, forwardStep);
        AddTo(*pos, step);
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
    bool canUse = 1;
    if (i == 0) {
        BattleUnit *unit = battle->unitArray.At(i);
        if (!unit)
            canUse = 0;
        else {
            int turn = battle->turn + 1;
            bool locked = battle->HasFlags(0x80) || battle->HasFlags(0x100);
            BattleSide *side = battle->side;
            int busy = (i + side)->houguCount != 0;
            bool idle = !(unit->houguUses | busy);
            BattleUnitArray &unitArray = battle->unitArray;
            BattleUnit *enemy = unitArray.u[1];

            switch (unit->kind) {
            case CHARA_SABER:
                if (enemy->kind == 0x97)
                    canUse = idle;
                else
                    canUse = (turn > 3 && idle) ? !locked : 0;
                break;
            case CHARA_ARCHER:
                if (enemy->kind == 0x97)
                    canUse = idle;
                else
                    canUse = (unit->chargeLevel > 5 && unit->chargeLevel != 10 && !busy && idle) ? !locked : 0;
                break;
            case CHARA_CASTER:
                if (enemy->kind == 0x97)
                    canUse = idle;
                else
                    canUse = ((int)unit->uses > 8 && !busy && idle) ? !locked : 0;
                break;
            case CHARA_GILGAMESH: {
                bool usable = idle;
                if (enemy->kind != 0x97) {
                    int low = (turn > 4 && ((int *)unit->foe) &&
                                  Chara_GetHpPercent((Actor *)AS_POINTER(*((int *)unit->foe))) < 30.0f)
                                  ? 1
                                  : 0;
                    usable = low & !busy & (idle != 0);
                }
                canUse = usable;
                break;
            }
            case CHARA_ELIZABETH_PARTNER: {
                int low = Chara_GetHpPercent(unit->actor) <= 50.0f;
                canUse = low & !busy & (idle != 0);
                break;
            }
            }
        }
        if (canUse)
            canUse = Chara_GetSkill(unit->actor, 10, 1, 0) != -1;
    }
    return canUse;
}

inline bool HasEffect18(const int *u, int f)
{
    const int (*p)[3] = (const int (*)[3])u;
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasBit(p, i, f))
            n++;
    return n > 0;
}

static inline void FailSkill(Battle *battle, int i, unsigned char *usable)
{
    usable[i] = 0;
    battle->unitFlags[i] |= UNIT_ACTION_NONE;
}

#define CHOSEN_SKILL(skill)                                                                                            \
    if (action == 0x1F) {                                                                                              \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, 0xA, enhanced, 0);                                                         \
    } else {                                                                                                           \
        int skillSlot = BattleAction_GetSkillSlot(action);                                                             \
        unit = Battle_UnitAt(battle->units, i);                                                                        \
        skill = Chara_GetSkill(unit->actor, skillSlot, enhanced, 0);                                                   \
    }

int Battle_JudgeSkills(Battle *battle, int *cmds, int slot, unsigned char *out)
{
    int result = -1;
    if (BattleCmd_IsSkill(cmds[0]) && BattleCmd_IsSkill(cmds[1])) {
        unsigned char usable[2];
        int skills[2];
        float speeds[2];
        for (int i = 0; i < 2; i++) {
            usable[i] = 0;
            skills[i] = -1;
            speeds[i] = 0.0f;
            BattleUnit *unit;
            int action = Battle_GetUnitActionForCmd(battle, i, cmds[i], 0);
            int enhanced = 0;
            if (i == 1 || (unit = Battle_UnitAt(battle->units, i), HasEffect18(((int *)&unit->effects), 0x1B)))
                enhanced = 1;
            CHOSEN_SKILL(skills[i])
            if (skills[i] != -1) {
                usable[i] = BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), skills[i], slot);
                if (usable[i]) {
                    unit = Battle_UnitAt(battle->units, i);
                    speeds[i] =
                        (float)(Chara_GetAgility((Actor *)((Addr)unit->actor)) * SkillData_Get1C(skills[i])) / 100.0f;
                } else
                    skills[i] = -1;
            }
        }
        if (skills[0] == 0x24 || skills[1] == 0x24) {
            for (int i = 0; i < 2; i++) {
                if (skills[i] == 0x24) {
                    int otherSkill = skills[i ? 0 : 1];
                    if (otherSkill == 0x196) {
                        result = i == 0 ? 0xB : 0xC;
                        break;
                    } else if (otherSkill == 0x157) {
                        FailSkill(battle, i, usable);
                    } else if (SkillData_Get1A(otherSkill)) {
                        result = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        FailSkill(battle, i, usable);
                    }
                }
            }
            if (result != -1)
                return result;
        }
        if (skills[0] == 0x157 || skills[1] == 0x157) {
            for (int i = 0; i < 2; i++) {
                if (skills[i] == 0x157) {
                    int otherSkill = skills[i ? 0 : 1];
                    if (otherSkill == 0x24) {
                        FailSkill(battle, i, usable);
                    } else if (otherSkill == 0x190 || otherSkill == 0x1AB) {
                        FailSkill(battle, i, usable);
                    } else if (SkillData_Get1A(otherSkill)) {
                        result = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        FailSkill(battle, i, usable);
                    }
                }
            }
            if (result != -1)
                return result;
        }
        if (usable[0]) {
            result = !usable[1] ? 5 : skills[0] == 0x2C ? 3 : skills[1] == 0x2C ? 4 : speeds[0] < speeds[1] ? 4 : 3;
        } else
            result = usable[1] ? 6 : -1;
    } else if (BattleCmd_IsSkill(cmds[0]) || BattleCmd_IsSkill(cmds[1])) {
        for (int i = 0; i < 2; i++) {
            if (BattleCmd_IsSkill(cmds[i])) {
                BattleUnit *unit;
                const int *effects;
                int action = Battle_GetUnitActionForCmd(battle, i, cmds[i], 0);
                int enhanced = 0;
                if (i == 1 || (unit = Battle_UnitAt(battle->units, i), effects = ((int *)&unit->effects),
                                  HasEffect18(effects, 0x1B)))
                    enhanced = 1;
                int skill;
                CHOSEN_SKILL(skill)
                if (skill != -1) {
                    if (skill == 0x24 || skill == 0x97 || skill == 0x157) {
                        if (((cmds[i ? 0 : 1]) == 2 || (cmds[i ? 0 : 1]) == 3) &&
                            BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), skill, slot))
                            return i == 0 ? 7 : 8;
                        battle->unitFlags[i] |= UNIT_ACTION_NONE;
                        *out = 1;
                        return -1;
                    }
                    if (BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), skill, slot)) {
                        result = SkillData_Get1A(skill) == 1 ? (i == 0 ? 5 : 6) : (i == 0 ? 3 : 4);
                    } else {
                        *out = 1;
                        result = -1;
                    }
                }
            }
        }
    }
    return result;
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

static inline void ShowRequestedLog(Battle *battle, int i, int other)
{
    if (battle->logRequests[i].kind != 0 && !(battle->unitFlags[other] & UNIT_ACTION_GUARDS)) {
        BattleHud_SetLog(battle->hud, i, 0);
        if (battle->logRequests[i].kind == 1) {
            battle->hud->ShowChain(i, battle->logRequests[i].chain);
        } else if (battle->logRequests[i].kind == 2) {
            battle->hud->ShowNextChain(i, battle->logRequests[i].chain, battle->logRequests[i].chainIndex);
        } else if (battle->logRequests[i].kind == 3) {
            battle->hud->CloseChain(i);
        }
        if (battle->logRequests[other].kind == 3) {
            battle->hud->CloseChain(other);
            battle->logRequests[other].kind = 0;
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
    unsigned char landed[2];
    landed[0] = 0;
    landed[1] = 0;
    for (int i = 0; i < 2; i++) {
        int other = i == 0;
        id[i] = -1;
        BattleUnit *unit = battle->unitArray.At(i);
        BattleUnit *foe = unit->foe;
        if (unit) {
            if (BattleUnit_TakeHit(unit)) {
                bool skipsHit = false;
                if (ActionAt(battle->actions, battle->actionIdx) == 7 ||
                    ActionAt(battle->actions, battle->actionIdx) == 8)
                    skipsHit = true;
                else if (battle->stateFlags & BATTLE_STEP_UNIT_ACTIONS) {
                    if (!(battle->unitFlags[i] & UNIT_ACTION_EVEN)) {
                        UnitHit hit = *(UnitHit *)&unit->hitDamage;
                        id[i] = BattleUnit_ApplyHit(foe, hit, Has(battle->unitFlags[i], UNIT_ACTION_BOTH_HIT));
                        landed[i] = 1;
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
                    landed[i] = 1;
                }
                if (Has(unit->condFlags, UNIT_COND_FOE_GUARDS) && !skipsHit) {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
                    landed[i] = 0;
                }
                if ((battle->unitFlags[i] & UNIT_ACTION_EVEN) && !skipsHit) {
                    battle->endFlags |= BATTLE_ENDS_EVEN;
                    battle->endDelay = g_Battle->camera->evenView.endDelay;
                } else if ((battle->unitFlags[i] & UNIT_ACTION_BOTH_HIT) && !skipsHit) {
                    battle->endFlags |= BATTLE_ENDS_BOTH_HIT;
                    battle->endDelay = g_Battle->camera->finishView.endDelay;
                }
                if (!skipsHit) {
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
                ShowRequestedLog(battle, i, other);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *unit = battle->unitArray.At(i);
        BattleUnit *foe = unit->foe;
        if (unit) {
            if (landed[i]) {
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
            result = Chara_CountSkills((Addr)unit->actor);
        }
    }
    return result;
}
