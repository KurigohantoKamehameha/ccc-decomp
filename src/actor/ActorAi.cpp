#include "game/script_state.h"
#include "game/motion_set.h"
#include "game/mem_globals.h"
#include "game/design_data_funcs.h"
#include "game/heap3_funcs.h"
#include "game/array_funcs.h"
#include "game/var_funcs.h"
#include "game/actor.h"
#include "game/actor_actions.h"
#include "game/actor_fade.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/ai_conditions.h"
#include "game/ai_events.h"
#include "game/ai_script.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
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

using namespace vec_ops;

extern "C" {
extern const double g_TurnActionAngle;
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
            if (trigger && (trigger->flags & DESIGN_MARKER_BUTTON))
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
        actor->stateFlags &= ~(ACTOR_STATE_CUSTOM_BLEND | ACTOR_STATE_UNTARGETABLE | 0x1010);
        actor->actionFlags = 0;
        actor->motionSet->flags |= MOTION_SET_FADE;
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
    if (!(actor->model.frame < Motion_GetLength(actor->model.motion)))
        return 0.0f;
    return Motion_GetLength(actor->model.motion) - actor->model.frame;
}

inline bool IsPressed(const PadButton &button)
{
    return button.pressed == PAD_PRESSED;
}

inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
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
    if (actor->stateFlags & (ACTOR_STATE_BUSY | 4))
        return ACTION_NONE;
    if (actor->flags & ACTOR_DEFEATED)
        return ACTION_DEFEATED;
    if (Event_IsActive())
        return ACTION_IDLE;
    if (actor->kind == ACTOR_KIND_PLAYER) {
        if (IsPressed(g_Pad.btn[PAD_CROSS])) {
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
                if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > g_TurnActionAngle &&
                    !(actor->stateFlags & ACTOR_STATE_NO_STEERING) && g_Camera->modeFrames >= 4) {
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
                if (done)
                    action = GetWalkOrRun(actor);
            }
        } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > g_TurnActionAngle &&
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
        if (fabs(Actor_GetStickTurn(actor, 0) * RAD_TO_DEG) > g_TurnActionAngle &&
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

void Actor_ResetAiScript(Actor *actor, const int *offsets)
{
    while (*offsets != -1) {
        int running = 1;
        unsigned char *cursor = (unsigned char *)(actor->script.base + *offsets);
        do {
            unsigned int size;
            switch (((unsigned int *)cursor)[0]) {
            case AI_COMMAND_IF:
                cursor += 12;
                break;
            case AI_COMMAND_SET:
                cursor += 16;
                break;
            case AI_COMMAND_END:
                running = 0;
                break;
            case AI_COMMAND_SET_FLAG:
                cursor += 12;
                break;
            case AI_COMMAND_SAY_RANDOM:
                size = 8 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case AI_COMMAND_SAY_RANDOM_ONCE:
                ((unsigned int *)cursor)[2] = 0;
                size = 12 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case AI_COMMAND_CLEAR_LOG:
                cursor += 4;
                break;
            case AI_COMMAND_SET_TIMER:
                cursor += 8;
                break;
            case AI_COMMAND_SET_RANDOM_TIMER:
                cursor += 12;
                break;
            case AI_COMMAND_SAY_RANDOM_PAIR:
                size = 8 + ((unsigned int *)cursor)[1] * 32;
                cursor += size;
                break;
            case AI_COMMAND_SAY_BY_SERVANT_ONCE:
                cursor += 56;
                break;
            case AI_COMMAND_SAY_BY_SERVANT:
                cursor += 52;
                break;
            case AI_COMMAND_JUMP_IF:
                cursor += 16;
                break;
            case AI_COMMAND_SAY_RANDOM_ONCE_IF:
                size = 20 + ((unsigned int *)cursor)[3] * 16;
                cursor += size;
                break;
            case AI_COMMAND_RUN_SUB_SCRIPT:
                cursor += 4;
                break;
            case AI_COMMAND_SAY_ALL_ONCE:
                cursor += 8;
                break;
            case AI_COMMAND_CHASE_FOE_ONCE:
                cursor += 16;
                break;
            case AI_COMMAND_SET_GOAL:
                cursor += 8;
                break;
            }
        } while (running);
        ++offsets;
    }
}

int Actor_CheckMasterMpHalf(Actor *actor)
{
    Actor *player;
    if (actor->cooldown <= 0 && (player = Actor_FindByKind(ACTOR_KIND_PLAYER)) != 0) {
        float mp = (float)Chara_GetMp(player);
        if (mp / (float)Chara_GetMaxMp(player) >= 0.5f) {
            actor->cooldown = 300;
            return 1;
        }
    }
    return 0;
}

void Actor_TickCooldown(Actor *actor)
{
    if (actor->cooldown <= 0)
        return;
    actor->cooldown--;
    if (actor->cooldown > 0)
        return;
    actor->cooldown = 0;
}

inline Actor *Foe(Actor *actor)
{
    return Actor_FindByKind((actor->group ^ 1) * 2);
}

// Not inline functions: SNC then loads the arguments in another order.
#define SAY_LINE_TEXT(lines, index)                                                                                    \
    {                                                                                                                  \
        int voice = (lines + AI_LINE_VOICE)[index];                                                                    \
        int *voiceId = (int *)((int)actor->script.base + voice);                                                       \
        DungeonHud_PushLog((lines + AI_LINE_SPEAKER)[index], actor->script.base + (lines + AI_LINE_TEXT)[index],       \
            *voiceId, (lines + AI_LINE_TIME)[index], 0);                                                               \
    }
#define SAY_LINE(lines, index)                                                                                         \
    if ((lines)[index] != -1) {                                                                                        \
        SAY_LINE_TEXT((lines), index);                                                                                 \
    }

static inline int ChooseGoal(Actor *actor, Actor *subject)
{
    int done;
    int index = AI_GOAL_HUNT_ENEMIES;
    if (!Actor_CheckAiCondition(subject, AICOND_ENEMIES_GT, 0)) {
        index = AI_GOAL_COLLECT_TREASURE;
        if (!Actor_CheckAiCondition(subject, AICOND_OBJECTS_GT, 0))
            index = Actor_IsTargetable(subject, 0) ? 2 : -1;
    }
    actor->aiGoal = index;
    done = 1;
    return done;
}

void Actor_RunAiScript(Actor *actor, int *program, int hold)
{
    int done = 0;
    for (; *program != -1; program++) {
        int *command = (int *)((int)actor->script.base + *program);
        int run = 1;
        while (run) {
            Actor *subject = actor;
            switch ((unsigned)*command) {
            case AI_COMMAND_IF: {
                int n = command[1];
                if (n >= AICOND_ON_FOE) {
                    subject = Foe(actor);
                    n -= AICOND_ON_FOE;
                }
                run = Actor_CheckAiCondition(subject, n, command[2]);
                command += 3;
                break;
            }
            case AI_COMMAND_SET:
                switch (command[1]) {
                case 0:
                    switch (command[2]) {
                    case 0:
                    case 16:
                        if (ActorMgr_CountEnemies()) {
                            actor->aiGoal = command[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 1:
                        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED)) {
                            actor->aiGoal = command[2];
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
                            actor->aiGoal = command[2];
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
                        actor->aiGoal = command[2];
                        done = 1;
                        break;
                    case -1: {
                        Actor *subject = Foe(actor);
                        done = ChooseGoal(actor, subject);
                        break;
                    }
                    }
                    break;
                case 1:
                    if (command[3] == 0 && actor->pendingTrigger == -1) {
                        actor->pendingTrigger = command[2];
                        done = 1;
                        command[3] = 1;
                    } else
                        run = 0;
                    break;
                }
                command += 4;
                break;
            case AI_COMMAND_END:
                run = 0;
                break;
            case AI_COMMAND_SET_FLAG:
                Flag_Set(command[1], command[2]);
                command += 3;
                break;
            case AI_COMMAND_SAY_RANDOM: {
                int n = command[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *lines = command + 2;
                    Rng rng;
                    int index = rng.Next() % n;
                    SAY_LINE(lines, index * AI_LINE_SIZE);
                }
                command += n * AI_LINE_SIZE + 2;
                break;
            }
            case AI_COMMAND_SAY_RANDOM_ONCE: {
                int n = command[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !command[2]) {
                    int *lines = command + 3;
                    Rng rng;
                    int index = rng.Next() % n;
                    SAY_LINE(lines, index * AI_LINE_SIZE);
                    command[2] = 1;
                }
                command += n * AI_LINE_SIZE + 3;
                break;
            }
            case AI_COMMAND_CLEAR_LOG:
                DungeonHud_ClearLog();
                command++;
                break;
            case AI_COMMAND_SET_TIMER:
                actor->aiTimer = command[1];
                command += 2;
                break;
            case AI_COMMAND_SET_RANDOM_TIMER: {
                int low = command[1];
                Rng rng;
                actor->aiRandomTimer = low + rng.Next() % (command[2] - command[1]);
                command += 3;
                break;
            }
            case AI_COMMAND_SAY_RANDOM_PAIR: {
                int n = command[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *lines = command + 2;
                    Rng rng;
                    int index = rng.Next() % n;
                    if (lines[index * (2 * AI_LINE_SIZE)] != -1) {
                        SAY_LINE_TEXT(lines, index * (2 * AI_LINE_SIZE));
                        SAY_LINE(lines + AI_LINE_SIZE, index * (2 * AI_LINE_SIZE));
                    }
                }
                command += n * (2 * AI_LINE_SIZE) + 2;
                break;
            }
            case AI_COMMAND_SAY_BY_SERVANT_ONCE: {
                int *lines = command + 2;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !command[1]) {
                    int index = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        index = 0;
                        break;
                    case CHARA_ARCHER:
                        index = 1;
                        break;
                    case CHARA_CASTER:
                        index = 2;
                        break;
                    default:
                        index = 0;
                        break;
                    }
                    SAY_LINE(lines, index * AI_LINE_SIZE);
                    command[1] = 1;
                }
                command += 14;
                break;
            }
            case AI_COMMAND_SAY_BY_SERVANT: {
                int *lines = command + 1;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int index = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        index = 0;
                        break;
                    case CHARA_ARCHER:
                        index = 1;
                        break;
                    case CHARA_CASTER:
                        index = 2;
                        break;
                    case CHARA_GILGAMESH:
                        index = 3;
                        break;
                    default:
                        index = 0;
                        break;
                    }
                    SAY_LINE(lines, index * AI_LINE_SIZE);
                }
                command += 13;
                break;
            }
            case AI_COMMAND_JUMP_IF: {
                int n = command[1];
                if (n >= AICOND_ON_FOE) {
                    subject = Foe(actor);
                    n -= AICOND_ON_FOE;
                }
                run = 1;
                if (Actor_CheckAiCondition(subject, n, command[2])) {
                    int offset = command[3];
                    command = (int *)((int)actor->script.base + offset);
                } else
                    command += 4;
                break;
            }
            case AI_COMMAND_SAY_RANDOM_ONCE_IF: {
                int n = command[1], value = command[2], count = command[3], once = command[4];
                if (n >= AICOND_ON_FOE) {
                    subject = Foe(actor);
                    n -= AICOND_ON_FOE;
                }
                run = Actor_CheckAiCondition(subject, n, value);
                if (run && !Flag_Get(FLAG_AI_MOTIONS_OFF) && !once) {
                    int *lines = command + 5;
                    Rng rng;
                    int index = rng.Next() % count;
                    SAY_LINE(lines, index * AI_LINE_SIZE);
                    command[4] = 1;
                }
                command += count * AI_LINE_SIZE + 5;
                break;
            }
            case AI_COMMAND_RUN_SUB_SCRIPT: {
                FieldScene *scene = (FieldScene *)Field_Get();
                if (scene)
                    FieldScene_RunSubScript(scene);
                command++;
                break;
            }
            case AI_COMMAND_SAY_ALL_ONCE: {
                int n = command[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !command[2]) {
                    int *lines = command + 3;
                    for (int i = 0; i < n; i++)
                        SAY_LINE(lines, i * AI_LINE_SIZE);
                    command[2] = 1;
                }
                command += n * AI_LINE_SIZE + 3;
                break;
            }
            case AI_COMMAND_CHASE_FOE_ONCE:
                if (command[1] == 0 && command[2] == AI_GOAL_CHASE_FOE && command[3] == 0) {
                    if (Actor_IsTargetable(Foe(actor), 0)) {
                        actor->aiGoal = AI_GOAL_CHASE_FOE;
                        command[3] = 1;
                    } else
                        run = 0;
                }
                command += 4;
                break;
            case AI_COMMAND_SET_GOAL:
                actor->aiGoal = command[1];
                command += 2;
                break;
            }
        }
        if (done)
            break;
    }
    if (!hold)
        actor->aiEvents &= ~AI_EVENT_OPENED_TREASURE;
}

int Actor_CheckAiCondition(Actor *actor, int condition, int value)
{
    using namespace vec_ops;
    switch (condition) {
    case AICOND_AUTO_WINS_GT:
        if (actor->autoWinCount > value)
            return 1;
        break;
    case AICOND_AUTO_WINS_LT:
        if (actor->autoWinCount < value)
            return 1;
        break;
    case AICOND_AUTO_WINS_GE:
        if (actor->autoWinCount >= value)
            return 1;
        break;
    case AICOND_AUTO_WINS_LE:
        if (actor->autoWinCount <= value)
            return 1;
        break;
    case AICOND_AUTO_WINS_EQ:
        if (actor->autoWinCount == value)
            return 1;
        break;
    case AICOND_TREASURES_GT:
        if (actor->treasureCount > value)
            return 1;
        break;
    case AICOND_TREASURES_LT:
        if (actor->treasureCount < value)
            return 1;
        break;
    case AICOND_TREASURES_GE:
        if (actor->treasureCount >= value)
            return 1;
        break;
    case AICOND_TREASURES_LE:
        if (actor->treasureCount <= value)
            return 1;
        break;
    case AICOND_TREASURES_EQ:
        if (actor->treasureCount == value)
            return 1;
        break;
    case AICOND_AI_VALUE_GT:
        if (g_GameState.aiValue > value)
            return 1;
        break;
    case AICOND_AI_VALUE_LT:
        if (g_GameState.aiValue < value)
            return 1;
        break;
    case AICOND_AI_VALUE_GE:
        if (g_GameState.aiValue >= value)
            return 1;
        break;
    case AICOND_AI_VALUE_LE:
        if (g_GameState.aiValue <= value)
            return 1;
        break;
    case AICOND_AI_VALUE_EQ:
        if (g_GameState.aiValue == value)
            return 1;
        break;
    case AICOND_HP_GT:
        if (Chara_GetHpPercent(actor) > value)
            return 1;
        break;
    case AICOND_HP_LT:
        if (Chara_GetHpPercent(actor) < value)
            return 1;
        break;
    case AICOND_HP_GE:
        if (Chara_GetHpPercent(actor) >= value)
            return 1;
        break;
    case AICOND_HP_LE:
        if (Chara_GetHpPercent(actor) <= value)
            return 1;
        break;
    case AICOND_HP_EQ:
        if (Chara_GetHpPercent(actor) == value)
            return 1;
        break;
    case AICOND_MP_GT:
        if (Chara_GetMpPercent(actor) > value)
            return 1;
        break;
    case AICOND_MP_LT:
        if (Chara_GetMpPercent(actor) < value)
            return 1;
        break;
    case AICOND_MP_GE:
        if (Chara_GetMpPercent(actor) >= value)
            return 1;
        break;
    case AICOND_MP_LE:
        if (Chara_GetMpPercent(actor) <= value)
            return 1;
        break;
    case AICOND_MP_EQ:
        if (Chara_GetMpPercent(actor) == value)
            return 1;
        break;
    case AICOND_PARTNER_HP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) > value)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) < value)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) >= value)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) <= value)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) == value)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) > value)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) < value)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) >= value)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) <= value)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) == value)
            return 1;
        break;
    }
    case AICOND_ENEMIES_GT:
        if (ActorMgr_CountEnemies() > value)
            return 1;
        break;
    case AICOND_ENEMIES_LT:
        if (ActorMgr_CountEnemies() < value)
            return 1;
        break;
    case AICOND_ENEMIES_GE:
        if (ActorMgr_CountEnemies() >= value)
            return 1;
        break;
    case AICOND_ENEMIES_LE:
        if (ActorMgr_CountEnemies() <= value)
            return 1;
        break;
    case AICOND_ENEMIES_EQ:
        if (ActorMgr_CountEnemies() == value)
            return 1;
        break;
    case AICOND_OBJECTS_GT:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) > value)
            return 1;
        break;
    case AICOND_OBJECTS_LT:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) < value)
            return 1;
        break;
    case AICOND_OBJECTS_GE:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) >= value)
            return 1;
        break;
    case AICOND_OBJECTS_LE:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) <= value)
            return 1;
        break;
    case AICOND_OBJECTS_EQ:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED) == value)
            return 1;
        break;
    case AICOND_FLAG_ON:
        if (Flag_Get(value))
            return 1;
        break;
    case AICOND_FLAG_OFF:
        if (!Flag_Get(value))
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
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= value)
                return 1;
        } else if (c * 4 >= value)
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
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= value)
                return 1;
        } else if (c * 4 <= value)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount > value)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount < value)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount >= value)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount <= value)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount == value)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount > value)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount < value)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount >= value)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount <= value)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount == value)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_GE: {
        float distance;
        if (!Actor_FindNearestByLevel(actor, &distance, -1, 0))
            break;
        if (distance >= value)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_LE: {
        float distance;
        if (!Actor_FindNearestByLevel(actor, &distance, -1, 0))
            break;
        if (distance <= value)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_GE: {
        float distance;
        if (!FieldObj_FindNearest(&actor->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, &distance))
            break;
        if (distance >= value)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_LE: {
        float distance;
        if (!FieldObj_FindNearest(&actor->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, &distance))
            break;
        if (distance <= value)
            return 1;
        break;
    }
    case AICOND_FIRST_LOCK_OFF:
        if (!actor->firstLock)
            return 1;
        break;
    case AICOND_EVENT:
        if (actor->aiEvents & value)
            return 1;
        break;
    case AICOND_PARTNER_EVENT: {
        Actor *other = actor->partner;
        if (!other)
            break;
        if (other->aiEvents & value)
            return 1;
        break;
    }
    case AICOND_FRAME_GE:
        if (actor->frameCounter >= value)
            return 1;
        break;
    case AICOND_FRAME_LE:
        if (actor->frameCounter <= value)
            return 1;
        break;
    case AICOND_LEADER_EVENT: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->aiEvents & value)
            return 1;
        break;
    }
    case AICOND_STATE_ON:
        if (actor->stateFlags & value)
            return 1;
        break;
    case AICOND_STATE_OFF:
        if (!(actor->stateFlags & value))
            return 1;
        break;
    case AICOND_SECOND_LOCK_OFF:
        if (!actor->secondLock)
            return 1;
        break;
    case 0x4B:
        if (actor->f3C8 >= value)
            return 1;
        break;
    case 0x4C:
        if (actor->f3C8 <= value)
            return 1;
        break;
    case 0x4D:
        if (actor->f3C8 == value)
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
        if (Day_GetRound() == value)
            return 1;
        break;
    case AICOND_CHAPTER:
        if (g_Save.chapter == value)
            return 1;
        break;
    case 0x53:
        if (FieldObj_CountByFlags(FIELD_OBJ_TREASURE, 0x1010020) == value)
            return 1;
        break;
    case AICOND_BATTLE_COUNT:
        if (g_Save.battleCount == value)
            return 1;
        break;
    case AICOND_ENEMY_NEAR: {
        float distance;
        Actor *other = Actor_FindNearestByLevel(actor, &distance, 0, 0);
        if (!other || (other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        if (distance < 12.0f) {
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
        if (other->id == value)
            return 1;
        break;
    }
    case AICOND_EVENT_ID:
        if (actor->aiEventId == value)
            return 1;
        break;
    case AICOND_NOT_TALKING:
        if (!DungeonHud_IsTalking())
            return 1;
        break;
    case AICOND_GOAL_NOT:
        if (actor->aiGoal != value)
            return 1;
        break;
    case AICOND_PLAYER_ID:
        if (g_Save.playerId == value)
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
        float distance;
        if (!Actor_FindNearestByLevel(actor, &distance, -1, s_hunt_e))
            break;
        if (distance <= value)
            return 1;
        break;
    }
    case AICOND_SERVANT_FLAG: {
        switch (g_Save.servantId) {
        case CHARA_SABER:
            if (Flag_Get(0x8B5))
                return value;
            break;
        case CHARA_ARCHER:
            if (Flag_Get(0x8BD))
                return value;
            break;
        case CHARA_CASTER:
            if (Flag_Get(0x8C5))
                return value;
            break;
        }
        return value ^ 1;
    }
    case 0x5F:
        break;
    case AICOND_AREA_NOT:
        if (g_GameState.area != value)
            return 1;
        break;
    case AICOND_SAME_FLOOR:
        if (Area_GetFloor(g_GameState.area) == Area_GetFloor(value))
            return 1;
        break;
    case AICOND_FIELD_FLAG_ON:
        if (Field_GetFlags() & value)
            return 1;
        break;
    case AICOND_FIELD_FLAG_OFF:
        if (!(Field_GetFlags() & value))
            return 1;
        break;
    case AICOND_FOE_EVENT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (other->aiEvents & value)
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
        if (Var_Get(VAR_STORY_PROGRESS) != value) {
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
        if (Flag_Get(value))
            return 1;
        break;
    case AICOND_FLAG_OFF_2:
        if (!Flag_Get(value))
            return 1;
        break;
    case AICOND_STORY_GE:
        if (Var_Get(VAR_STORY_PROGRESS) >= value)
            return 1;
        break;
    case AICOND_STORY_LE:
        if (Var_Get(VAR_STORY_PROGRESS) <= value)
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
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= value)
                return 1;
        } else if (c * 4 <= value)
            return 1;
        break;
    }
    case 0x6E: {
        Actor *other = (Actor *)Field_Get();
        if (!other)
            break;
        if (other->respawnTime == value)
            return 1;
        break;
    }
    case AICOND_PLAYING_ACTION:
        if (((int *)actor->motionSet) && actor->action == value && !(*((int *)actor->motionSet) & 2))
            return 1;
        break;
    case 0x70:
        if (Var_Get(0x64) == value)
            return 1;
        break;
    case AICOND_AREA:
        if (g_GameState.area == value)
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
    actor->motionSet->flags &= ~MOTION_SET_FADE;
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

extern "C" {
}

inline Script *NewSubScripts(Actor *actor)
{
    Script *subs = 0;
    int count = actor->script2.subCount;
    int block = (int)Heap3_NewArrayTagged(count * sizeof(Script) + g_ArrayHeaderSize, 1);
    if (block) {
        int header = g_ArrayHeaderSize;
        subs = (Script *)func_0898854C((void *)(block + header), count, sizeof(Script), Script_Init, 0);
    }
    return subs;
}

void Actor_InitAiScript(Actor *actor)
{
    bool found = false;
    int marker = actor->scriptMarker, none = -1;
    Script *script = &actor->script2;
    if (marker != none && BgField_GetDesign() &&
        DesignData_FindScriptMarker((DesignData *)BgField_GetDesign(), actor->scriptMarker)) {
        *script = *Field_GetScript();
        int *base = 0;
        base = (int *)actor->script2.base;
        actor->aiStates = (int)((char *)base + base[actor->scriptMarker + 2]);
        found = true;
    }
    if (!found) {
        *script = actor->script;
        actor->aiStates = (int)(actor->script2.base + *(int *)actor->aiStates);
    }
    actor->script2.exitCode = 0;
    actor->script2.owner = script;
    actor->script2.subCount = 1;
    if (actor->async)
        actor->script2.subs = NewSubScripts(actor);
    else
        actor->script2.subs = (Script *)__vec_new(0, actor->script2.subCount, sizeof(Script), Script_Init);
    for (int i = 0; i < actor->script2.subCount; i++) {
        actor->script2.subs[i].owner = script;
        actor->script2.subs[i].base = actor->script2.base;
    }
    actor->script2.flags |= SCRIPT_KEEP_VARS;
    actor->script2.flags |= SCRIPT_KEEP_TASKS;
    actor->script2.flags |= SCRIPT_KEEP_FILE;
    Actor_SetAiState(actor, 0);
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
    if (actor->fx) {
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
    actor->aiFlags = actor->aiFlags & ~ACTOR_AI_PATH_DONE;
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
        if (field && DungeonMap_IsBetween((DungeonMap *)field, (Vec3 *)&result, (Vec3 *)&start, (Vec3 *)&end))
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
    if (!((g_GameState.flags) & GAME_DUNGEON))
        return;
    if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->fadeStep == ACTOR_FADE_STEPS || (actor->flags & ACTOR_CULLED)))
        return;
    if (actor->flags & (ACTOR_IN_AUTO_BATTLE | 0x10000000))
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
    if (!(flags & (ACTOR_IS_MASTER | ACTOR_IS_PARTNER))) {
        return 0;
    }
    if ((flags & ACTOR_IS_MASTER) && !actor->partner) {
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

inline int IsPressedByte(const PadButton &button)
{
    return (unsigned char)(button.pressed == PAD_PRESSED);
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

static inline void RunEnterScript(Script *script, TriggerZone *best)
{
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
}

static inline void LeaveCurrentZone(Actor *actor, int force, Script *script, Vec3WA &unused, Vec3WA &position)
{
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
}

static inline void EnterZone(Actor *actor, Script *script, TriggerZone *best, Vec3WA &position)
{
    RunEnterScript(script, best);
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

static inline void EnterDesignZone(Script *script, TriggerZone *zone, int id, int force)
{
    TriggerZone *current = (TriggerZone *)FieldTrigger_GetZone();
    if (zone == current)
        return;
    int *entry = (int *)script->base + id;
    if (current && !force) {
        Script *sub = &script->subs[2];
        if (sub->base + entry[2] == sub->base + *((int *)script->base + current->Id() + 2)) {
            FieldTrigger_SetZone((int)zone);
            return;
        }
    }
    Script_PrepareSubAt(script, 2, entry[2]);
    Script_UpdateSub(script, 2);
    FieldTrigger_SetZone((int)zone);
}

void Actor_UpdateTriggerZone(Actor *actor, int force)
{
    using namespace vec_ops;
    Script *script = Field_GetScript();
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
    LeaveCurrentZone(actor, force, script, unused, position);
    for (AreaShapeNode *node = (*(AreaShapeNode *)&g_AreaShapeList).next; node != ((AreaShapeNode *)&g_AreaShapeList);
        node = node->next) {
        AreaShape *area = node->shape;
        if (area->flags & AREA_SHAPE_DISABLED)
            continue;
        if (!area->shape && !area->fieldObj && !area->owner)
            continue;
        TriggerZone *zone = (TriggerZone *)area->shape;
        Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : &zone->position;
        short id = zone->Id();
        if (id == -1)
            continue;
        if ((actor->flags & ACTOR_USES_AI) && !(zone->flags & DESIGN_MARKER_FOR_AI))
            continue;
        if (!(actor->flags & ACTOR_USES_AI) && (zone->flags & DESIGN_MARKER_FOR_AI))
            continue;
        if (area->fieldObj && (area->fieldObj->flags & FIELD_OBJ_DISABLED))
            continue;
        if (!(DESIGN_MARKER_ZONE & zone->flags)) {
            if (!Sphere_Overlaps((const Vec3Copy *)&position, (const Vec3Copy *)center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)&position))
            continue;
        if (zone->flags & DESIGN_MARKER_ZONE) {
            EnterDesignZone(script, zone, id, force);
            continue;
        }
        if (force)
            continue;
        if (zone->flags & DESIGN_MARKER_BUTTON) {
            if (!IsPressedByte(g_Pad.btn[PAD_CIRCLE])) {
                if (!(zone->flags & DESIGN_MARKER_TOUCH))
                    continue;
            } else
                FieldTrigger_SetLastId(-1);
        } else if (!(zone->flags & DESIGN_MARKER_TOUCH))
            continue;
        float priority = 0.0f;
        if (best) {
            int bestKind = best->flags & (DESIGN_MARKER_BUTTON | DESIGN_MARKER_TOUCH);
            int kind = zone->flags & (DESIGN_MARKER_BUTTON | DESIGN_MARKER_TOUCH);
            if (bestKind == (DESIGN_MARKER_BUTTON | DESIGN_MARKER_TOUCH) && kind == DESIGN_MARKER_TOUCH)
                continue;
            if (kind == (DESIGN_MARKER_BUTTON | DESIGN_MARKER_TOUCH) && bestKind == DESIGN_MARKER_TOUCH)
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
    EnterZone(actor, script, best, position);
}

void Actor_EnterTriggerZone(Actor *actor)
{
    Script *script = Field_GetScript();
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
        if (area->flags & AREA_SHAPE_DISABLED)
            continue;
        if (!area->shape && !area->fieldObj && !area->owner)
            continue;
        TriggerZone *zone = (TriggerZone *)area->shape;
        Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : &zone->position;
        short id = zone->Id();
        if (id == -1)
            continue;
        if ((actor->flags & ACTOR_USES_AI) && !(zone->flags & DESIGN_MARKER_FOR_AI))
            continue;
        if (!(actor->flags & ACTOR_USES_AI) && (zone->flags & DESIGN_MARKER_FOR_AI))
            continue;
        if (area->fieldObj && (area->fieldObj->flags & FIELD_OBJ_DISABLED))
            continue;
        if (!(DESIGN_MARKER_ZONE & zone->flags)) {
            if (!Sphere_Overlaps((const Vec3Copy *)&position, (const Vec3Copy *)center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)&position))
            continue;
        if (zone->flags & DESIGN_MARKER_ZONE) {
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
            Actor_SetPosVec(actor->partner, &actor->position);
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
    Vec3W offset;
    Actor_GetPos(actor, &offset);
    Vec3W goal = *(Vec3W *)&actor->aiPos;
    Sub(t, goal, offset);
    offset = t;
    Normalize(t, offset);
    offset = t;
    float direction = sceVfpuScalarAtan2(offset.x, offset.z);
    float turn = Angle_AbsDiffRad(Actor_GetYaw(actor), direction);
    float half = arc * 0.5f;
    if (fabs(turn * RAD_TO_DEG) < half)
        return 1;
    return 0;
}

static inline void SubThrough(Vec3WA *out, Vec3WA *from, Vec3WA *to, Vec3WA *temp)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, from, to);
    temp->x = r.x;
    temp->y = r.y;
    temp->z = r.z;
    *out = *temp;
}

static inline void NormalizeThrough(Vec3WA *out, Vec3WA *source, Vec3WA *temp)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, source);
    temp->x = r.x;
    temp->y = r.y;
    temp->z = r.z;
    *out = *temp;
}

static inline void TransformPoint(Vec3WA *point, Mat44A *matrix)
{
    Vec4A out, in;
    in.x = point->x;
    in.y = point->y;
    in.z = point->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, matrix, &in);
    if (out.w != 0.0f) {
        point->x = out.x / out.w;
        point->y = out.y / out.w;
        point->z = out.z / out.w;
    } else {
        point->x = out.x;
        point->y = out.y;
        point->z = out.z;
    }
}

int Actor_IsTargetInView(Actor *actor, float fov)
{
    Vec3WA temp;
    Mat44A rotation;
    Vec3WA forward;
    Vec3WA toGoal;
    Actor_GetPos(actor, &forward);
    toGoal = actor->aiPos;
    toGoal.y += 2.0f;
    SubThrough(&toGoal, &toGoal, &forward, &temp);
    NormalizeThrough(&toGoal, &toGoal, &temp);
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotY(&rotation, &rotation, Actor_GetYaw(actor));
    TransformPoint(&forward, &rotation);
    NormalizeThrough(&forward, &forward, &temp);
    float angle = Vec3_PitchDiff(&forward, &toGoal);
    float half = fov * 0.5f;
    if (angle * RAD_TO_DEG < half)
        return 1;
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
    int distance;
    float l;
    Actor_GetPos(actor, &p);
    q = (*(Vec3W *)&actor->aiPos);
    distance = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &p, &q);
    if (distance == -1 || distance < 4) {
        GetPathDistanceSub(d, &p, &q);
        h = d;
        h.y = 0.0f;
        return Vfpu_Sqrtf(h.x * h.x + h.y * h.y + h.z * h.z) - r;
    }
    return distance * 4 - r;
}

void Actor_SetScriptEntry(Actor *actor, int entry)
{
    actor->scriptEntry = entry;
}

inline void Set(Pos3W &pos, const Vec3 &p)
{
    pos.x = p.x;
    pos.y = p.y;
    pos.z = p.z;
}

void Actor_FollowPath(Actor *actor)
{
    Pos3W position, goal, offset;
    int count;
    short direction = 0;
    if (actor->pathId != -1) {
        const Vec3 *points = (const Vec3 *)Field_GetPoint(actor->pathId, (int)&count);
        if (points) {
            float reach = actor->speed + 0.1f;
            if (actor->pathTo == -1)
                Set(goal, points[actor->pathFrom]);
            else
                Set(goal, points[actor->pathTo]);
            Actor_GetPos(actor, &position);
            offset = position - goal;
            offset.y = 0.0f;
            int cells = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &position, &goal);
            if (cells >= 4)
                direction = NavGrid_GetDirection((NavGrid *)BgField_GetNavigation(), &position, &goal);
            if (Length(offset) <= reach || (cells >= 4 && !direction)) {
                if (actor->pathTo != -1)
                    actor->pathFrom = actor->pathTo;
                else
                    actor->pathTo = actor->pathFrom;
                actor->pathTo++;
                if (actor->pathTo >= count) {
                    actor->pathTo = 0;
                    actor->aiFlags |= ACTOR_AI_PATH_DONE;
                }
            } else if (actor->pathTo == -1 && cells >= 4 && direction) {
                Pos3W step, cell;
                NavGrid_DirToVec((Vec3 *)&step, direction);
                goal = step;
                goal *= 4.0f;
                NavGrid_GetCellCenter((NavGrid *)BgField_GetNavigation(), (Vec3 *)&position, (Vec3 *)&cell);
                goal += cell;
            }
            *(Pos3W *)&actor->pathGoal = goal;
        }
    }
}
