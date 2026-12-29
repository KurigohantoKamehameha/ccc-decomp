#include "game/actor_fade.h"
#include "game/ai_events.h"
#include "game/angle.h"
#include "game/actor_kinds.h"
#include "game/actor.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/ai_conditions.h"
#include "game/area_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"
#include "game/bg_field_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/day_funcs.h"
#include "game/design_parts.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_map_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/field_status_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/master_funcs.h"
#include "game/motion_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/pad.h"
#include "game/party_funcs.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/shape_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/sphere_funcs.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/angle_funcs.h"

extern "C" {
extern const double D_089AF428;
int Var_Get(int);
extern const char s_hunt_e[1], s_mll[1];
}

int Actor_GetReactionAction(Actor *actor)
{
    int action;
    if (actor->stateFlags & ACTOR_STATE_HAS_REACTION) {
        actor->stateFlags &= ~ACTOR_STATE_HAS_REACTION;
    } else {
        return -1;
    }
    int hp;
    if (actor->flags & ACTOR_IS_MASTER) {
        hp = actor->partner ? Chara_GetHp(actor->partner) : 1;
    } else {
        hp = Chara_GetHp(actor);
    }
    if (hp <= 0 || (actor->flags & ACTOR_DEFEATED)) {
        if (actor->reactions & 0x10)
            action = 14;
        else if (actor->reactions & 0x20)
            action = 7;
        else
            action = ACTION_DEFEATED;
    } else {
        if (actor->reactions & 0x10)
            action = 14;
        else if (actor->reactions & 0x20)
            action = 7;
        else if (actor->reactions & ACTOR_REACTION_POISONED)
            action = ACTION_POISONED;
        else if (actor->reactions & ACTOR_REACTION_STUNNED)
            action = ACTION_STUNNED;
        else if (actor->reactions & 0x200)
            action = 22;
        else if (actor->reactions & ACTOR_REACTION_STUN_TICK)
            action = ACTION_STUN_TICK;
        else
            action = ACTION_HIT;
    }
    if (action != ACTION_NONE) {
        actor->currentAction = ACTION_NONE;
        Actor_HaltMove(actor);
    }
    return action;
}

int Actor_GetForcedAction(Actor *actor)
{
    if (!(actor->stateFlags & ACTOR_STATE_HAS_FORCED_ACTION))
        return -1;
    actor->stateFlags &= ~ACTOR_STATE_HAS_FORCED_ACTION;
    return 0xF;
}

typedef struct SkillData SkillData;

int Actor_CanPaySkillCost(Actor *actor, int *requiredCost)
{
    int maxCost = 0;
    if (requiredCost) {
        *requiredCost = 0;
    }

    int index = 0;
    do {
        SkillData *skill = (SkillData *)Master_GetEquipSkill(actor, index, 2);
        int kind = SkillData_Get12((int)skill);
        if (kind >= 106 && kind < 109) {
            int cost = SkillData_Get08((int)skill);
            if (maxCost < cost) {
                maxCost = cost;
            }
        }
        ++index;
    } while (index < 2);

    if (requiredCost) {
        *requiredCost = maxCost;
    }
    if (Chara_GetMp(actor) < maxCost) {
        return 0;
    }
    return 1;
}

int Actor_GetRuleAction(Actor *actor)
{
    int action = ACTION_NONE;
    if (!(actor->stateFlags & ACTOR_STATE_FREE) || Event_IsActive() || (actor->flags & 0x8000400) ||
        !(g_GameState.flags & GAME_DUNGEON) || (actor->flags & (ACTOR_HAS_PRIMARY_ACTION | ACTOR_HAS_SECONDARY_ACTION)))
        return ACTION_NONE;

    if (!(actor->options & 0x40)) {
        if (!actor->kind) {
            if (!(FieldStatus_GetFlags() & 0x1C0))
                return ACTION_NONE;
            DesignMarker *trigger = (DesignMarker *)FieldTrigger_GetCurrentAndScript(0);
            if (trigger && (trigger->flags & 2))
                return ACTION_NONE;
        }
        if ((actor->options & 0x20) || (actor->stateFlags & 4))
            action = Actor_MatchRules(actor, actor->altRules);
        else
            action = Actor_MatchRules(actor, actor->rules);
    }
    if (action != ACTION_NONE)
        actor->stateFlags |= ACTOR_STATE_BUSY;
    return action;
}

int Actor_ApplyAction(Actor *actor)
{
    if (actor->flags & ACTOR_HAS_PRIMARY_ACTION) {
        actor->action = actor->primaryAction;
        actor->currentAction = ACTION_NONE;
        actor->flags &= ~(ACTOR_HAS_PRIMARY_ACTION | ACTOR_HAS_SECONDARY_ACTION);
        actor->stateFlags |= ACTOR_STATE_BUSY;
        actor->stateFlags &= ~ACTOR_STATE_FREE;
    } else if (actor->flags & ACTOR_HAS_SECONDARY_ACTION) {
        actor->action = actor->secondaryAction;
        actor->currentAction = ACTION_NONE;
        actor->flags &= ~ACTOR_HAS_SECONDARY_ACTION;
        actor->stateFlags |= ACTOR_STATE_BUSY;
        actor->stateFlags &= ~ACTOR_STATE_FREE;
    }
    if (actor->action != actor->currentAction) {
        actor->fCC = 0x1000000;
        actor->fD0 = -1;
        actor->currentAction = actor->action;
        actor->maxTurn = 35.0f;
        if (!(actor->stateFlags & ACTOR_STATE_CUSTOM_BLEND))
            actor->model.blendStep = 0.25f;
        actor->stateFlags &= ~0x20021010u;
        actor->actionFlags = 0;
        actor->motionSet->flags |= 4;
        Script_PrepareSub(&actor->script, actor->actions[actor->action]);
        Actor_SetSpeedFixed(actor, 0x100);
        return 1;
    }
    return 0;
}

int Actor_ChooseAction(Actor *actor)
{
    int action;

    if (!(actor->flags & ACTOR_RERUN_SCRIPT))
        Actor_UpdateBusyState(actor);
    action = Actor_GetRuleAction(actor);
    if (action != ACTION_NONE)
        return action;
    action = Actor_GetMoveAction(actor);
    if (action != ACTION_NONE)
        return action;
    return ACTION_NONE;
}

void Actor_UpdateScript(Actor *actor)
{
    ScriptContext_SetActor(actor);
    int action = Actor_ChooseAction(actor);
    if (action != ACTION_NONE)
        actor->action = action;
    Actor_ApplyAction(actor);
    Script_Update(&actor->script, 1);
}

int Actor_MatchRules(Actor *actor, ActorRule *rules)
{
    int result = -1;
    int cost = 0;
    if (!actor->kind) {
        Actor *partner = actor->partner;
        if (partner && ((partner->stateFlags & ACTOR_STATE_DISABLED) || (partner->flags & ACTOR_UNLINKED)))
            return -1;
        if (!Area_AllowsAiRules())
            return -1;
    }
    for (; rules->buttonSet != -1; rules++) {
        unsigned input;
        switch (rules->buttonSet) {
        case 0:
            input = actor->buttons[0];
            break;
        case 1:
            input = actor->buttons[1];
            break;
        case 2:
            input = actor->buttons[2];
            break;
        case 3:
            input = actor->buttons[3];
            break;
        case 4:
            input = actor->buttons[4];
            break;
        default:
            input = 0;
            break;
        }
        if (!(actor->buttons[0] & rules->heldButtons) && rules->heldButtons)
            continue;
        if (!(input & rules->buttons))
            continue;
        if ((actor->options & rules->requiredOptions) != rules->requiredOptions)
            continue;
        if (rules->needsFirstLockFree && actor->firstLock)
            continue;
        if (rules->needsSecondLockFree && actor->secondLock)
            continue;
        if (rules->costsMp && !Actor_CanPaySkillCost(actor, &cost))
            continue;
        if (rules->costsMp)
            Chara_AddMp(actor, (int)-(float)cost);
        result = rules->action;
    }
    return result;
}

inline float GetTimeLeft(const Actor *actor)
{
    if (!actor->model.motion)
        return 0.0f;
    if (!(actor->model.frame < Motion_GetLength((Motion *)actor->model.motion)))
        return 0.0f;
    return Motion_GetLength((Motion *)actor->model.motion) - actor->model.frame;
}

inline bool IsPressed(const PadButton &button)
{
    return button.pressed == 0;
}

inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline int GetWalkOrRun(Actor *actor)
{
    Pos2 stick;
    stick.x = actor->stickX;
    stick.y = actor->stickY;
    int action = ACTION_WALK;
    if ((actor->buttons[0] & 0xF) || !(stick.x * stick.x + stick.y * stick.y < 0.9f * 0.9f))
        action = ACTION_RUN;
    return action;
}

int Actor_GetMoveAction(Actor *actor)
{
    int action = ACTION_NONE;
    if (!(actor->stateFlags & ACTOR_STATE_FREE))
        return ACTION_NONE;
    if (actor->stateFlags & 6)
        return ACTION_NONE;
    if (actor->flags & ACTOR_DEFEATED)
        return ACTION_DEFEATED;
    if (Event_IsActive())
        return ACTION_IDLE;
    if (actor->kind == ACTOR_KIND_PLAYER) {
        if (IsPressed(g_Pad.btn[10])) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                actor->stateFlags |= ACTOR_STATE_BUSY;
                action = ACTION_PLAYER_BUTTON;
                if (actor->action != ACTION_PLAYER_BUTTON)
                    PlaySe(0x33, false);
            }
        } else if (actor->action == ACTION_PLAYER_BUTTON) {
            bool done = false;
            if (GetTimeLeft(actor) <= 22.0f)
                done = true;
            if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
                if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > D_089AF428 &&
                    !(actor->stateFlags & ACTOR_STATE_NO_STEERING) && g_Camera->modeFrames >= 4) {
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
                if (done)
                    action = GetWalkOrRun(actor);
            }
        } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > D_089AF428 &&
                !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
                if (g_Camera->modeFrames >= 4) {
                    action = ACTION_TURN;
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
            } else
                action = GetWalkOrRun(actor);
        } else
            action = ACTION_IDLE;
    } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
        if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > D_089AF428 &&
            !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
            if (g_Camera->modeFrames >= 4) {
                action = ACTION_TURN;
                actor->stateFlags |= ACTOR_STATE_BUSY;
                actor->stateFlags &= ~ACTOR_STATE_FREE;
            }
        } else
            action = GetWalkOrRun(actor);
    } else
        action = ACTION_IDLE;
    return action;
}

void Actor_ResetAiScript(Actor *table, const int *offsets)
{
    while (*offsets != -1) {
        int running = 1;
        unsigned char *cursor = (unsigned char *)(table->script.base + *offsets);
        do {
            unsigned int size;
            switch (((unsigned int *)cursor)[0]) {
            case 0:
                cursor += 12;
                break;
            case 1:
                cursor += 16;
                break;
            case 3:
                running = 0;
                break;
            case 4:
                cursor += 12;
                break;
            case 8:
                size = 8 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case 9:
                ((unsigned int *)cursor)[2] = 0;
                size = 12 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case 10:
                cursor += 4;
                break;
            case 11:
                cursor += 8;
                break;
            case 12:
                cursor += 12;
                break;
            case 13:
                size = 8 + ((unsigned int *)cursor)[1] * 32;
                cursor += size;
                break;
            case 14:
                cursor += 56;
                break;
            case 15:
                cursor += 52;
                break;
            case 16:
                cursor += 16;
                break;
            case 17:
                size = 20 + ((unsigned int *)cursor)[3] * 16;
                cursor += size;
                break;
            case 18:
                cursor += 4;
                break;
            case 19:
                cursor += 8;
                break;
            case 20:
                cursor += 16;
                break;
            case 21:
                cursor += 8;
                break;
            }
        } while (running);
        ++offsets;
    }
}

int Actor_CheckMasterMpHalf(Actor *actor)
{
    void *a;
    if (actor->cooldown <= 0 && (a = Actor_FindByKind(ACTOR_KIND_PLAYER)) != 0) {
        float x = (float)Chara_GetMp((Actor *)a);
        if (x / (float)Chara_GetMaxMp((Actor *)a) >= 0.5f) {
            actor->cooldown = 300;
            return 1;
        }
    }
    return 0;
}

void Actor_TickCooldown(Actor *actor)
{
    if (actor->cooldown <= 0) {
        return;
    }
    actor->cooldown = (actor->cooldown - 1);
    if (actor->cooldown > 0) {
        return;
    }
    actor->cooldown = 0;
}

inline Actor *Foe(Actor *actor)
{
    return Actor_FindByKind((actor->group ^ 1) * 2);
}

void Actor_RunAiScript(Actor *actor, int *prog, int hold)
{
    int done = 0;
    for (; *prog != -1; prog++) {
        int *p = (int *)((int)actor->script.base + *prog);
        int run = 1;
        while (run) {
            Actor *subject = actor;
            switch ((unsigned)*p) {
            case 0: {
                int n = p[1];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = Actor_CheckAiCondition(subject, n, p[2]);
                p += 3;
                break;
            }
            case 1:
                switch (p[1]) {
                case 0:
                    switch (p[2]) {
                    case 0:
                    case 16:
                        if (ActorMgr_CountEnemies()) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 1:
                        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED)) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        if (Actor_IsTargetable(Foe(actor), 0)) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                        actor->aiGoal = p[2];
                        done = 1;
                        break;
                    case -1: {
                        Actor *subject = Foe(actor);
                        int k = 0;
                        if (!Actor_CheckAiCondition(subject, 0x23, 0)) {
                            k = 1;
                            if (!Actor_CheckAiCondition(subject, 0x28, 0))
                                k = Actor_IsTargetable(subject, 0) ? 2 : -1;
                        }
                        actor->aiGoal = k;
                        done = 1;
                        break;
                    }
                    }
                    break;
                case 1:
                    if (p[3] == 0 && actor->pendingTrigger == -1) {
                        actor->pendingTrigger = p[2];
                        done = 1;
                        p[3] = 1;
                    } else
                        run = 0;
                    break;
                }
                p += 4;
                break;
            case 3:
                run = 0;
                break;
            case 4:
                Flag_Set(p[1], p[2]);
                p += 3;
                break;
            case 8: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *m = p + 2;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                }
                p += n * 4 + 2;
                break;
            }
            case 9: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[2]) {
                    int *m = p + 3;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[2] = 1;
                }
                p += n * 4 + 3;
                break;
            }
            case 10:
                DungeonHud_ClearLog();
                p++;
                break;
            case 11:
                actor->aiTimer = p[1];
                p += 2;
                break;
            case 12: {
                int lo = p[1];
                Rng r;
                actor->aiRandomTimer = lo + r.Next() % (p[2] - p[1]);
                p += 3;
                break;
            }
            case 13: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *m = p + 2;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 8] != -1) {
                        {
                            int txt = (m + 3)[k * 8];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 0)[k * 8], (int)actor->script.base + (m + 1)[k * 8], *q, (m + 2)[k * 8], 0);
                        }
                        if ((m + 4)[k * 8] != -1) {
                            int txt = (m + 7)[k * 8];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 4)[k * 8], (int)actor->script.base + (m + 5)[k * 8], *q, (m + 6)[k * 8], 0);
                        }
                    }
                }
                p += n * 8 + 2;
                break;
            }
            case 14: {
                int *m = p + 2;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[1]) {
                    int k = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        k = 0;
                        break;
                    case CHARA_ARCHER:
                        k = 1;
                        break;
                    case CHARA_CASTER:
                        k = 2;
                        break;
                    default:
                        k = 0;
                        break;
                    }
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[1] = 1;
                }
                p += 14;
                break;
            }
            case 15: {
                int *m = p + 1;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int k = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        k = 0;
                        break;
                    case CHARA_ARCHER:
                        k = 1;
                        break;
                    case CHARA_CASTER:
                        k = 2;
                        break;
                    case CHARA_GILGAMESH:
                        k = 3;
                        break;
                    default:
                        k = 0;
                        break;
                    }
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                }
                p += 13;
                break;
            }
            case 16: {
                int n = p[1];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = 1;
                if (Actor_CheckAiCondition(subject, n, p[2])) {
                    int o = p[3];
                    p = (int *)((int)actor->script.base + o);
                } else
                    p += 4;
                break;
            }
            case 17: {
                int n = p[1], v = p[2], cnt = p[3], once = p[4];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = Actor_CheckAiCondition(subject, n, v);
                if (run && !Flag_Get(FLAG_AI_MOTIONS_OFF) && !once) {
                    int *m = p + 5;
                    Rng r;
                    int k = r.Next() % cnt;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[4] = 1;
                }
                p += cnt * 4 + 5;
                break;
            }
            case 18: {
                int f = Field_Get();
                if (f)
                    FieldScene_RunSubScript((FieldScene *)f);
                p++;
                break;
            }
            case 19: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[2]) {
                    int *m = p + 3;
                    for (int i = 0; i < n; i++)
                        if (m[i * 4] != -1) {
                            int txt = (m + 3)[i * 4];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 0)[i * 4], (int)actor->script.base + (m + 1)[i * 4], *q, (m + 2)[i * 4], 0);
                        }
                    p[2] = 1;
                }
                p += n * 4 + 3;
                break;
            }
            case 20:
                if (p[1] == 0 && p[2] == 3 && p[3] == 0) {
                    if (Actor_IsTargetable(Foe(actor), 0)) {
                        actor->aiGoal = 3;
                        p[3] = 1;
                    } else
                        run = 0;
                }
                p += 4;
                break;
            case 21:
                actor->aiGoal = p[1];
                p += 2;
                break;
            }
        }
        if (done)
            break;
    }
    if (!hold)
        actor->aiEvents &= ~AI_EVENT_OPENED_TREASURE;
}

int Actor_CheckAiCondition(Actor *actor, int op, int id)
{
    using namespace vec_ops;
    switch (op) {
    case AICOND_AUTO_WINS_GT:
        if (actor->autoWinCount > id)
            return 1;
        break;
    case AICOND_AUTO_WINS_LT:
        if (actor->autoWinCount < id)
            return 1;
        break;
    case AICOND_AUTO_WINS_GE:
        if (actor->autoWinCount >= id)
            return 1;
        break;
    case AICOND_AUTO_WINS_LE:
        if (actor->autoWinCount <= id)
            return 1;
        break;
    case AICOND_AUTO_WINS_EQ:
        if (actor->autoWinCount == id)
            return 1;
        break;
    case AICOND_TREASURES_GT:
        if (actor->treasureCount > id)
            return 1;
        break;
    case AICOND_TREASURES_LT:
        if (actor->treasureCount < id)
            return 1;
        break;
    case AICOND_TREASURES_GE:
        if (actor->treasureCount >= id)
            return 1;
        break;
    case AICOND_TREASURES_LE:
        if (actor->treasureCount <= id)
            return 1;
        break;
    case AICOND_TREASURES_EQ:
        if (actor->treasureCount == id)
            return 1;
        break;
    case AICOND_AI_VALUE_GT:
        if (g_GameState.aiValue > id)
            return 1;
        break;
    case AICOND_AI_VALUE_LT:
        if (g_GameState.aiValue < id)
            return 1;
        break;
    case AICOND_AI_VALUE_GE:
        if (g_GameState.aiValue >= id)
            return 1;
        break;
    case AICOND_AI_VALUE_LE:
        if (g_GameState.aiValue <= id)
            return 1;
        break;
    case AICOND_AI_VALUE_EQ:
        if (g_GameState.aiValue == id)
            return 1;
        break;
    case AICOND_HP_GT:
        if (Chara_GetHpPercent(actor) > id)
            return 1;
        break;
    case AICOND_HP_LT:
        if (Chara_GetHpPercent(actor) < id)
            return 1;
        break;
    case AICOND_HP_GE:
        if (Chara_GetHpPercent(actor) >= id)
            return 1;
        break;
    case AICOND_HP_LE:
        if (Chara_GetHpPercent(actor) <= id)
            return 1;
        break;
    case AICOND_HP_EQ:
        if (Chara_GetHpPercent(actor) == id)
            return 1;
        break;
    case AICOND_MP_GT:
        if (Chara_GetMpPercent(actor) > id)
            return 1;
        break;
    case AICOND_MP_LT:
        if (Chara_GetMpPercent(actor) < id)
            return 1;
        break;
    case AICOND_MP_GE:
        if (Chara_GetMpPercent(actor) >= id)
            return 1;
        break;
    case AICOND_MP_LE:
        if (Chara_GetMpPercent(actor) <= id)
            return 1;
        break;
    case AICOND_MP_EQ:
        if (Chara_GetMpPercent(actor) == id)
            return 1;
        break;
    case AICOND_PARTNER_HP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) > id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) < id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) >= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) <= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) == id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) > id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) < id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) >= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) <= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) == id)
            return 1;
        break;
    }
    case AICOND_ENEMIES_GT:
        if (ActorMgr_CountEnemies() > id)
            return 1;
        break;
    case AICOND_ENEMIES_LT:
        if (ActorMgr_CountEnemies() < id)
            return 1;
        break;
    case AICOND_ENEMIES_GE:
        if (ActorMgr_CountEnemies() >= id)
            return 1;
        break;
    case AICOND_ENEMIES_LE:
        if (ActorMgr_CountEnemies() <= id)
            return 1;
        break;
    case AICOND_ENEMIES_EQ:
        if (ActorMgr_CountEnemies() == id)
            return 1;
        break;
    case AICOND_OBJECTS_GT:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) > id)
            return 1;
        break;
    case AICOND_OBJECTS_LT:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) < id)
            return 1;
        break;
    case AICOND_OBJECTS_GE:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) >= id)
            return 1;
        break;
    case AICOND_OBJECTS_LE:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) <= id)
            return 1;
        break;
    case AICOND_OBJECTS_EQ:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) == id)
            return 1;
        break;
    case AICOND_FLAG_ON:
        if (Flag_Get(id))
            return 1;
        break;
    case AICOND_FLAG_OFF:
        if (!Flag_Get(id))
            return 1;
        break;
    case AICOND_FOE_DISTANCE_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= id)
                return 1;
        } else if (c * 4 >= id)
            return 1;
        break;
    }
    case AICOND_FOE_DISTANCE_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= id)
                return 1;
        } else if (c * 4 <= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount > id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount < id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount >= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount <= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount == id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount > id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount < id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount >= id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount <= id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount == id)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_GE: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_LE: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_GE: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, &d))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_LE: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, &d))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_FIRST_LOCK_OFF:
        if (!actor->firstLock)
            return 1;
        break;
    case AICOND_EVENT:
        if (actor->aiEvents & id)
            return 1;
        break;
    case AICOND_PARTNER_EVENT: {
        Actor *other = actor->partner;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_FRAME_GE:
        if (actor->frameCounter >= id)
            return 1;
        break;
    case AICOND_FRAME_LE:
        if (actor->frameCounter <= id)
            return 1;
        break;
    case AICOND_LEADER_EVENT: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_STATE_ON:
        if (actor->stateFlags & id)
            return 1;
        break;
    case AICOND_STATE_OFF:
        if (!(actor->stateFlags & id))
            return 1;
        break;
    case AICOND_SECOND_LOCK_OFF:
        if (!actor->secondLock)
            return 1;
        break;
    case 0x4B:
        if (actor->f3C8 >= id)
            return 1;
        break;
    case 0x4C:
        if (actor->f3C8 <= id)
            return 1;
        break;
    case 0x4D:
        if (actor->f3C8 == id)
            return 1;
        break;
    case AICOND_FOE_TARGETABLE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (Actor_IsTargetable(other, 0))
            return 1;
        break;
    }
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x4F:
        return 0;
    case 0x50:
        break;
    case AICOND_ROUND:
        if (Day_GetRound() == id)
            return 1;
        break;
    case AICOND_CHAPTER:
        if (g_Save.chapter == id)
            return 1;
        break;
    case 0x53:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, 0x1010020) == id)
            return 1;
        break;
    case AICOND_BATTLE_COUNT:
        if (g_Save.battleCount == id)
            return 1;
        break;
    case AICOND_ENEMY_NEAR: {
        float d;
        Actor *other = Actor_FindNearestByLevel(actor, &d, 0, 0);
        if (!other || (other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        if (d < 12.0f) {
            if (actor->aiEvents & AI_EVENT_ENEMY_NEAR)
                break;
            actor->aiEvents |= AI_EVENT_ENEMY_NEAR;
            return 1;
        }
        actor->aiEvents &= ~AI_EVENT_ENEMY_NEAR;
        break;
    }
    case AICOND_LEADER_ID: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->id == id)
            return 1;
        break;
    }
    case AICOND_EVENT_ID:
        if (actor->aiEventId == id)
            return 1;
        break;
    case AICOND_NOT_TALKING:
        if (!DungeonHud_IsTalking())
            return 1;
        break;
    case AICOND_GOAL_NOT:
        if (actor->aiGoal != id)
            return 1;
        break;
    case AICOND_PLAYER_ID:
        if (g_Save.playerId == id)
            return 1;
        break;
    case AICOND_TIMER_OVER:
        if (!actor->aiTimer)
            return 1;
        break;
    case AICOND_RANDOM_TIMER_OVER:
        if (!actor->aiRandomTimer)
            return 1;
        break;
    case AICOND_HUNTED_NEAR: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, s_hunt_e))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_SERVANT_FLAG: {
        switch (g_Save.servantId) {
        case CHARA_SABER:
            if (Flag_Get(0x8B5))
                return id;
            break;
        case CHARA_ARCHER:
            if (Flag_Get(0x8BD))
                return id;
            break;
        case CHARA_CASTER:
            if (Flag_Get(0x8C5))
                return id;
            break;
        }
        return id ^ 1;
    }
    case 0x5F:
        break;
    case AICOND_AREA_NOT:
        if (g_GameState.area != id)
            return 1;
        break;
    case AICOND_SAME_FLOOR:
        if (Area_GetFloor(g_GameState.area) == Area_GetFloor(id))
            return 1;
        break;
    case AICOND_FIELD_FLAG_ON:
        if (Field_GetFlags() & id)
            return 1;
        break;
    case AICOND_FIELD_FLAG_OFF:
        if (!(Field_GetFlags() & id))
            return 1;
        break;
    case AICOND_FOE_EVENT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_MASTER_MP_HALF:
        if (!Actor_CheckMasterMpHalf(actor)) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case AICOND_STORY_IS:
        if (Var_Get(VAR_STORY_PROGRESS) != id) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case AICOND_STORY_PAST:
        if (Area_IsStoryPast())
            return 1;
        break;
    case AICOND_ESCAPED_LAST_BATTLE:
        if (Field_EscapedLastBattle())
            return 1;
        break;
    case AICOND_FLAG_ON_2:
        if (Flag_Get(id))
            return 1;
        break;
    case AICOND_FLAG_OFF_2:
        if (!Flag_Get(id))
            return 1;
        break;
    case AICOND_STORY_GE:
        if (Var_Get(VAR_STORY_PROGRESS) >= id)
            return 1;
        break;
    case AICOND_STORY_LE:
        if (Var_Get(VAR_STORY_PROGRESS) <= id)
            return 1;
        break;
    case AICOND_MELTLILITH_NEAR: {
        Actor *other = Actor_FindByName(s_mll);
        if (!other)
            break;
        if ((other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= id)
                return 1;
        } else if (c * 4 <= id)
            return 1;
        break;
    }
    case 0x6E: {
        Actor *other = (Actor *)Field_Get();
        if (!other)
            break;
        if (other->respawnTime == id)
            return 1;
        break;
    }
    case AICOND_PLAYING_ACTION:
        if (((int *)actor->motionSet) && actor->action == id && !(*((int *)actor->motionSet) & 2))
            return 1;
        break;
    case 0x70:
        if (Var_Get(0x64) == id)
            return 1;
        break;
    case AICOND_AREA:
        if (g_GameState.area == id)
            return 1;
        break;
    case 0x72:
        if (!Flag_Get(0x11DA))
            break;
        Flag_Set(0x11DA, 0);
        Field_SetFlag(0x1000000);
        return 1;
    }
    return 0;
}

void Actor_ResetPlayerTriggerZone(void)
{
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player) {
        if (Field_IsActive()) {
            FieldTrigger_SetZoneLeaveScript(0);
            FieldTrigger_SetZone(0);
        }
        Actor_UpdateTriggerZone(player, 1);
    }
}

int Actor_StartAutoBattle(Actor *actor)
{
    Actor *target = Actor_FindNearestByLevel(actor, 0, -1, 0);
    if (target) {
        unsigned int flag = 0x80000000u;
        int duration;
        actor->flags |= flag;
        if (actor->partner) {
            actor->partner->flags |= flag;
            actor->partner->targetActor = target;
        }
        duration = 30;
        if (Day_GetRound() == 4)
            duration = 90;
        actor->timer = duration;
        actor->targetActor = target;
        unsigned int flags = target->flags;
        target->targetActor = actor;
        target->flags = flags | flag;
        Field_PlayEncounterEffect(actor, target);
        return 1;
    }
    return 0;
}

void Actor_UpdateAutoBattle(Actor *actor)
{
    unsigned int flags = actor->flags;
    if (!(flags & 0x80000000u))
        return;

    unsigned int lifetime = actor->timer;
    if (lifetime == 0)
        return;
    --lifetime;
    actor->timer = lifetime;
    if (lifetime != 0)
        return;

    unsigned int clear = 0x7FFFFFFFu;
    actor->flags = flags & clear;
    ++actor->autoWinCount;
    if (actor->partner)
        actor->partner->flags &= clear;

    actor->targetActor->flags &= clear;
    actor->targetActor->flags |= ACTOR_DEFEATED;
    Actor_SetAction(actor->targetActor, ACTION_DEFEATED, 0);
    actor->targetActor = 0;
    --actor->autoBattleTimer;
}

static inline void PlaySpawnSound(Vec3A &origin, const Vec3A *position)
{
    if (position)
        origin = *position;
    Sound_PlaySeAtPos((int)g_Sound, 63, &origin, 5.0f, 24.0f, 1.0f, 0.0f);
}

void Actor_UpdateRespawn(Actor *actor)
{
    if (Flag_Get(FLAG_NO_RESPAWN))
        return;
    if (!(actor->flags & ACTOR_WAITING_RESPAWN))
        return;
    if (actor->respawnEvent == -1 || Event_IsActive())
        return;
    if (--actor->respawnTime > 0)
        return;
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player) {
        Vec3A delta, origin, diff;
        Vfpu_Vec3Sub(&diff, &player->position, &actor->spawnPos);
        delta.x = diff.x;
        delta.y = diff.y;
        delta.z = diff.z;
        float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 64.0f) {
            actor->respawnTime = 0;
            return;
        }
        if (distance < 144.0f) {
            PlaySpawnSound(origin, (const Vec3A *)&actor->spawnPos);
        }
    }
    Actor_SetPosVec(actor, &actor->spawnPos);
    Actor_SetAiState(actor, 0);
    ActorMgr_Link(actor);
    actor->flags &= ~(ACTOR_DEFEATED | ACTOR_WAITING_RESPAWN);
    Actor_StartOverlay(actor, 10, 3, 0, -1);
    Actor_SetAction(actor, ACTION_IDLE, 0);
    Chara_SetHp(actor, Chara_GetMaxHp(actor));
    Chara_SetMp(actor, Chara_GetMaxMp(actor));
    actor->fadeStep = ACTOR_FADE_STEPS;
    actor->safeTime = 0;
    actor->flags |= ACTOR_DISTANCE_FADING;
    actor->motionSet->flags &= ~4;
}

struct __attribute__((aligned(16))) ZeroVec3 {
    float x, y, z;

    ZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

void Actor_ResetAi(Actor *actor)
{
    memset(&actor->script2, 0, 0x180);
    actor->aiState = 0;
    ZeroVec3 zero;
    (ZeroVec3 &)actor->spawnPos = zero;
    (ZeroVec3 &)actor->aiSavedPos = zero;
    (ZeroVec3 &)actor->pathGoal = zero;
    actor->pathId = -1;
    actor->pathFrom = -1;
    actor->pathTo = -1;
    actor->aiFlags = 0;
    actor->homeRange = 5.0f;
    actor->arriveDistance = 15.0f;
    actor->pauseTime = 0;
    actor->patrolPoint = 0;
    actor->aiCycleWait = 0;
    actor->aiCycleActive = 0;
    actor->f3C8 = 0;
    actor->autoBattleTimer = 0;
    actor->aiTimer = 0;
    Rng rng;
    actor->aiRandomTimer = rng.Next() % 900 + 900;
    Actor_InitAiScript(actor);
}

void Actor_UpdateAiStub(Actor *actor)
{
}

void Actor_SetAiState(Actor *actor, int aiState)
{
    Script_PrepareSub(&actor->script2, ((int *)actor->aiStates)[aiState]);
    actor->aiFlags = actor->aiFlags & ~1;
    actor->aiState = aiState;
    actor->aiSubState = 0;
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    Actor_RestartAiCycle(actor);
}

void Actor_SetAiSubState(Actor *actor, int aiSubState)
{
    actor->aiSubState = aiSubState;
    actor->aiFlags = actor->aiFlags & ~1;
    Script_PrepareSub(&actor->script2, ((int *)actor->aiStates)[actor->aiState]);
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    return Actor_RestartAiCycle(actor);
}

inline int PickDashDelay(const ActorAiParams *params)
{
    int span = params->dashDelayMax - params->dashDelayMin;
    if (!span)
        span = params->dashDelayMin;
    return params->dashDelayMin + rand() % span;
}

void Actor_ResetAiDash(Actor *actor)
{
    actor->dashTimer = PickDashDelay(actor->aiParams);
    actor->aiFlags &= ~ACTOR_AI_DASH;
    if ((void *)actor->fx) {
        FieldEffect_Delete((int)((void *)actor->fx));
        actor->fx = 0;
    }
    actor->speedScale = 1.0f;
}

inline int PickPauseDelay(const ActorAiParams *params)
{
    int span = params->pauseDelayMax - params->pauseDelayMin;
    if (!span)
        span = params->pauseDelayMin;
    return params->pauseDelayMin + Rng().Next() % span;
}

void Actor_ResetAiPause(Actor *actor)
{
    actor->pauseTimer = PickPauseDelay(actor->aiParams);
}

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Actor_RestartAiCycle(Actor *actor)
{
    actor->aiCycleWait = rnd() % 150 + 150;
}

void Actor_SetPath(Actor *actor, const char *name)
{
    actor->pathFrom = 0;
    actor->pathTo = -1;
    actor->pathId = Field_FindPoint((int)name);
    actor->aiFlags = actor->aiFlags & ~4;
}

static inline void SetPoint(Vec3A &v, const Vec3 *points, int i)
{
    v.x = points[i].x;
    v.y = points[i].y;
    v.z = points[i].z;
}

int Actor_IsOnPath(Actor *actor)
{
    int path = actor->pathId;
    int count = 0;
    if (path == -1)
        return 0;
    Vec3A result, start, end;
    const Vec3 *points = (const Vec3 *)Field_GetPoint(path, (int)&count);
    if (!points)
        return 0;
    Actor_GetPos(actor, &actor->aiPos);
    for (int i = 0; i < count; i++) {
        SetPoint(start, points, i);
        if (i >= count - 1)
            break;
        SetPoint(end, points, i + 1);
        int field = BgField_Get();
        if (field && DungeonMap_IsBetween((void *)field, (Vec3 *)&result, (Vec3 *)&start, (Vec3 *)&end))
            return 1;
    }
    return 0;
}

inline int PickInRange(int max, int min)
{
    int span = max - min;
    if (span == 0)
        return min;
    return min + rand() % span;
}

void Actor_UpdateAi(Actor *actor)
{
    if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON))
        return;
    if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->fadeStep == ACTOR_FADE_STEPS || (actor->flags & ACTOR_CULLED)))
        return;
    if (actor->flags & 0x90000000)
        return;
    if (Party_IsDown())
        return;
    if (actor->hidden)
        return;
    ScriptContext_SetActor(actor);
    Actor_UpdateAiStub(actor);
    Actor_RunAiScript(actor, (int *)actor->aiScript, 1);
    if (Event_IsActive())
        return;
    if (actor->options & 0x8080)
        return;
    Script_Update(&actor->script2, 0);
    if (!(actor->options & 0x180)) {
        if (actor->dashTimer && --actor->dashTimer == 0) {
            int roll = rand() % 100 + 1;
            if (roll <= actor->aiParams->dashChance)
                actor->aiFlags |= ACTOR_AI_DASH;
            else
                Actor_ResetAiDash(actor);
        }
        if (actor->pauseTime) {
            actor->pauseTime -= 0x100;
            if (actor->pauseTime <= 0) {
                actor->pauseTime = 0;
                Actor_ResetAiPause(actor);
            }
        } else if (actor->pauseTimer && --actor->pauseTimer == 0) {
            int roll = rand() % 100 + 1;
            ActorAiParams *params = actor->aiParams;
            if (roll <= params->pauseChance) {
                actor->pauseTime = PickInRange(params->pauseTimeMax, params->pauseTimeMin) << 8;
                Actor_HaltMove(actor);
            } else
                Actor_ResetAiPause(actor);
        }
        if (actor->flags & ACTOR_ALWAYS_ACTIVE) {
            if (actor->aiCycleActive) {
                if (--actor->aiCycleActive == 0)
                    Actor_RestartAiCycle(actor);
            } else if (actor->aiCycleWait && --actor->aiCycleWait == 0) {
                Rng rng;
                actor->aiCycleActive = rng.Next() % 90 + 60;
            }
        }
    }
    if (actor->aiTimer)
        actor->aiTimer--;
    if (actor->aiRandomTimer)
        actor->aiRandomTimer--;
}

int Actor_RollPartnerGuard(Actor *actor)
{
    if (actor->kind) {
        return 0;
    }
    unsigned int flags = actor->flags;
    if (!(flags & 0x14000)) {
        return 0;
    }
    if ((flags & 0x4000) && !actor->partner) {
        return 0;
    }
    if (FieldStatus_GetFlags() & 0x20) {
        return 1;
    }
    Rng random;
    if (random.Next() % 30 < 10) {
        return 1;
    }
    return 0;
}

struct TriggerZone : DesignMarker {
    short Id() const { return id & 0xFFFF; }
};

inline int IsInside(AreaShape *area, TriggerZone *zone, const Vec3WA *point)
{
    using namespace vec_ops;
    const Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : (Vec3WA *)area->shape;
    return Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)point);
}

inline int UpdateTriggerZoneIsPressed(const PadButton &button)
{
    return (unsigned char)(button.pressed == 0);
}

inline void ClearPadToggle()
{
    void *field = (void *)Field_Get();
    if (field)
        FieldScene_ClearPadToggle((FieldScene *)field);
}

inline void Distance(Vec3WA &out, const Vec3WA &a, const Vec3WA &b)
{
    using namespace vec_ops;
    Vec3WA t, r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(t, r);
    out = t;
}

void Actor_UpdateTriggerZone(Actor *actor, int force)
{
    using namespace vec_ops;
    Script *script = (Script *)Field_GetScript();
    int hasDesign = BgField_GetDesign();
    TriggerZone *best = 0;
    float nearest = 999999.9f;
    if (actor->stateFlags & ACTOR_STATE_BUSY)
        return;
    if (!(actor->flags & ACTOR_USES_AI)) {
    } else if (!(actor->flags & ACTOR_IS_MASTER))
        return;
    if (!hasDesign)
        return;
    if (!script)
        return;
    if (Event_IsActive() == 1 && !force)
        return;
    if (g_GameState.flags & GAME_BATTLE_PENDING)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3WA unused, position;
    position.x = actor->pos.x;
    position.y = actor->pos.y;
    position.z = actor->pos.z;
    if (actor->pendingTrigger != -1 && !force) {
        int *scripts = (int *)FieldTrigger_GetScripts();
        Script_PrepareSubAt(script, 1, scripts[actor->pendingTrigger]);
        Script_UpdateSub(script, 1);
        actor->pendingTrigger = -1;
        if (Event_IsActive()) {
            FieldTrigger_SetCurrent(0, -1);
            FieldTrigger_SetLastId(-1);
            return;
        }
    }
    if (actor->kind == ACTOR_KIND_PLAYER && !force) {
        TriggerZone *current = (TriggerZone *)FieldTrigger_GetCurrentAndScript(&unused);
        if (current) {
            AreaShape *area = AreaShape_FindByShape(current);
            if (!area || !IsInside(area, current, &position)) {
                int leaveScript = FieldTrigger_GetLeaveScript();
                if (leaveScript)
                    Script_RunAt(script, (int *)leaveScript);
                FieldTrigger_ClearCurrent();
            }
        }
    }
    for (AreaShapeNode *node = (*(AreaShapeNode *)&g_AreaShapeList).next; node != ((AreaShapeNode *)&g_AreaShapeList);
        node = node->next) {
        AreaShape *area = node->shape;
        if (area->flags & 1)
            continue;
        if (!area->shape && !area->fieldObj && !area->owner)
            continue;
        TriggerZone *zone = (TriggerZone *)area->shape;
        Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : &zone->position;
        short id = zone->Id();
        if (id == -1)
            continue;
        if ((actor->flags & ACTOR_USES_AI) && !(zone->flags & 0x8000))
            continue;
        if (!(actor->flags & ACTOR_USES_AI) && (zone->flags & 0x8000))
            continue;
        if (area->fieldObj && (area->fieldObj->flags & FIELD_OBJ_DISABLED))
            continue;
        if (!(0x80 & zone->flags)) {
            if (!Sphere_Overlaps((const Vec3Copy *)&position, (const Vec3Copy *)center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)&position))
            continue;
        if (zone->flags & 0x80) {
            TriggerZone *current = (TriggerZone *)FieldTrigger_GetZone();
            if (zone == current)
                continue;
            int *entry = (int *)script->base + id;
            if (current && !force) {
                Script *sub = &script->subs[2];
                if (sub->base + entry[2] == sub->base + *((int *)script->base + current->Id() + 2)) {
                    FieldTrigger_SetZone((int)zone);
                    continue;
                }
            }
            Script_PrepareSubAt(script, 2, entry[2]);
            Script_UpdateSub(script, 2);
            FieldTrigger_SetZone((int)zone);
            continue;
        }
        if (force)
            continue;
        if (zone->flags & 2) {
            if (!UpdateTriggerZoneIsPressed(g_Pad.btn[9])) {
                if (!(zone->flags & 4))
                    continue;
            } else
                FieldTrigger_SetLastId(-1);
        } else if (!(zone->flags & 4))
            continue;
        float priority = 0.0f;
        if (best) {
            int bestKind = best->flags & 6;
            int kind = zone->flags & 6;
            if (bestKind == 6 && kind == 4)
                continue;
            if (kind == 6 && bestKind == 4)
                priority = 1.0f;
        }
        Vec3WA delta;
        Distance(delta, position, *center);
        float distance = Length(delta);
        do {
            if (nearest > distance)
                break;
            if (priority != 0.0f)
                break;
            goto next;
        } while (0);
        nearest = distance;
        best = zone;
    next:
    }
    if (best) {
        short id = best->Id();
        if (FieldTrigger_GetLastId() != id) {
            ClearPadToggle();
            FieldTrigger_SetCurrent((int)best, id);
            Script_PrepareSubAt(script, 1, *((int *)script->base + id + 2));
            Script_UpdateSub(script, 1);
            if (Event_IsActive()) {
                FieldTrigger_SetLastId(-1);
                FieldTrigger_SetScriptValue(0);
            }
        }
    }
    if (actor->kind)
        return;
    TriggerZone *current = (TriggerZone *)FieldTrigger_GetZone();
    if (!current)
        return;
    AreaShape *area = AreaShape_FindByShape(current);
    if (area && IsInside(area, current, &position))
        return;
    int leaveScript = FieldTrigger_GetZoneLeaveScript();
    if (leaveScript) {
        ClearPadToggle();
        Script_RunAt(script, (int *)leaveScript);
    }
    FieldTrigger_SetZoneLeaveScript(0);
    FieldTrigger_SetZone(0);
}

void Actor_EnterTriggerZone(Actor *actor)
{
    Script *script = (Script *)Field_GetScript();
    int hasDesign = BgField_GetDesign();
    if (actor->stateFlags & ACTOR_STATE_BUSY)
        return;
    if ((actor->flags & ACTOR_USES_AI) && !(actor->flags & ACTOR_IS_MASTER))
        return;
    if (!hasDesign)
        return;
    if (!script)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3WA position;
    position.x = actor->pos.x;
    position.y = actor->pos.y;
    position.z = actor->pos.z;
    for (AreaShapeNode *node = (*(AreaShapeNode *)&g_AreaShapeList).next; node != ((AreaShapeNode *)&g_AreaShapeList);
        node = node->next) {
        AreaShape *area = node->shape;
        if (area->flags & 1)
            continue;
        if (!area->shape && !area->fieldObj && !area->owner)
            continue;
        TriggerZone *zone = (TriggerZone *)area->shape;
        Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : &zone->position;
        short id = zone->Id();
        if (id == -1)
            continue;
        if ((actor->flags & ACTOR_USES_AI) && !(zone->flags & 0x8000))
            continue;
        if (!(actor->flags & ACTOR_USES_AI) && (zone->flags & 0x8000))
            continue;
        if (area->fieldObj && (area->fieldObj->flags & FIELD_OBJ_DISABLED))
            continue;
        if (!(0x80 & zone->flags)) {
            if (!Sphere_Overlaps((const Vec3Copy *)&position, (const Vec3Copy *)center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)&position))
            continue;
        if (zone->flags & 0x80) {
            TriggerZone *current = (TriggerZone *)FieldTrigger_GetZone();
            if (zone == current)
                continue;
            int *entry = (int *)script->base + id;
            if (current) {
                Script *sub = &script->subs[2];
                if (sub->base + entry[2] == sub->base + *((int *)script->base + current->Id() + 2)) {
                    FieldTrigger_SetZone((int)zone);
                    continue;
                }
            }
            Script_PrepareSubAt(script, 2, entry[2]);
            Script_UpdateSub(script, 2);
            FieldTrigger_SetZone((int)zone);
        }
        continue;
    }
}

void Actor_SwapWithPartner(const AnyVec3 *source, const AnyVec3 *target, Actor *actor)
{
    using namespace vec_ops;
    if ((actor->flags & ACTOR_IS_MASTER) && actor->partner) {
        Pos3W toActor, toPartner, t;
        Pos3W *pt = &t;
        Sub(toActor, *(const Pos3W *)source, *(Pos3W *)&actor->position);
        Sub(toPartner, *(const Pos3W *)source, *(Pos3W *)&actor->partner->position);
        if (LengthSquared(toActor) < LengthSquared(toPartner)) {
            Pos3W delta = *(Pos3W *)&actor->partner->position;
            Actor_SetPosVec(actor->partner, (Pos3W *)&actor->position);
            Actor_SetPosVec(actor, &delta);
            Sub(t, *(const Pos3W *)target, *(Pos3W *)&actor->position);
            delta = t;
            Actor_SetRotY(actor, sceVfpuScalarAtan2(delta.x, delta.z));
            Sub(t, *(const Pos3W *)target, *(Pos3W *)&actor->partner->position);
            delta = t;
            Actor_SetRotY(actor->partner, sceVfpuScalarAtan2(delta.x, delta.z));
        }
    }
}

int Actor_IsWithinFacingArc(Actor *actor, float arc)
{
    using namespace vec_ops_copy;
    Vec3W t;
    Vec3W p;
    Actor_GetPos(actor, &p);
    Vec3W q = (*(Vec3W *)&actor->aiPos);
    Sub(t, q, p);
    p = t;
    Normalize(t, p);
    p = t;
    float dir = sceVfpuScalarAtan2(p.x, p.z);
    float d = Angle_AbsDiffRad(Actor_GetYaw(actor), dir);
    float h = arc * 0.5f;
    if (fabs(d * RAD_TO_DEG) < h)
        return 1;
    return 0;
}

static inline void vsub(Vec3WA *dst, Vec3WA *actor, Vec3WA *b, Vec3WA *t)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, actor, b);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}

static inline void vnorm(Vec3WA *dst, Vec3WA *actor, Vec3WA *t)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, actor);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}

static inline void xform(Vec3WA *v, Mat44A *m)
{
    Vec4A out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, m, &in);
    if (out.w != 0.0f) {
        v->x = out.x / out.w;
        v->y = out.y / out.w;
        v->z = out.z / out.w;
    } else {
        v->x = out.x;
        v->y = out.y;
        v->z = out.z;
    }
}

int Actor_IsTargetInView(Actor *actor, float fov)
{
    Vec3WA t0;
    Mat44A m;
    Vec3WA v50;
    Vec3WA v60;
    Actor_GetPos(actor, &v50);
    v60 = (*(Vec3WA *)&actor->aiPos);
    v60.y += 2.0f;
    vsub(&v60, &v60, &v50, &t0);
    vnorm(&v60, &v60, &t0);
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 1.0f;
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, Actor_GetYaw(actor));
    xform(&v50, &m);
    vnorm(&v50, &v50, &t0);
    float ang = Vec3_PitchDiff(&v50, &v60);
    float half = fov * 0.5f;
    if (ang * RAD_TO_DEG < half) {
        return 1;
    }
    return 0;
}

inline void GetPathDistanceSub(Vec3W &o, const void *actor, const void *b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, actor, b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

float Actor_GetPathDistance(Actor *actor, float r)
{
    Vec3W h;
    Vec3Copy p;
    Vec3W q;
    Vec3W d;
    int k;
    float l;
    Actor_GetPos(actor, &p);
    q = (*(Vec3W *)&actor->aiPos);
    k = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &p, &q);
    if (k == -1 || k < 4) {
        GetPathDistanceSub(d, &p, &q);
        h = d;
        h.y = 0.0f;
        return Vfpu_Sqrtf(h.x * h.x + h.y * h.y + h.z * h.z) - r;
    }
    return k * 4 - r;
}

void Actor_SetScriptEntry(Actor *actor, int entry)
{
    actor->scriptEntry = entry;
}
