#include "game/ref.h"
#include "game/addr.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/game_state_funcs.h"
#include "game/item_funcs.h"
#include "game/player_funcs.h"
#include "game/proc_funcs.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"
#include "game/motion_set.h"
#include "game/effect.h"
#include "game/collision.h"
#include "game/actor_flags.h"
#include "game/ai_events.h"

using namespace vec_ops;

#define F(k) (((float *)script->pc)[k])
#define SELF g_ScriptContext.actor

inline int GetCharaEffect(int k)
{
    int id = 0x11F4004;
    if (k == 0x61 || k == 0x70)
        id = 0x11F4005;
    return id;
}

inline void SetMotionPaused(Actor *actor, bool paused)
{
    actor->model.motionPaused = paused;
}

inline void GetPointAt(Actor *actor, int k, Vec3WA &o, float a, float b, float c)
{
    Actor_ResolvePosition(actor, k, &o, a, b, c);
}

FORCE_INLINE void SetResult(Script *script, Addr value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void SetPrimaryAction(Script *script, int *&action)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &action);
    if (SELF) {
        SELF->primaryAction = *action;
        SELF->flags |= ACTOR_HAS_PRIMARY_ACTION;
    }
}

FORCE_INLINE void SetSecondaryAction(Script *script, int *&action)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &action);
    if (SELF) {
        SELF->secondaryAction = *action;
        SELF->flags |= ACTOR_HAS_SECONDARY_ACTION;
    }
}

FORCE_INLINE void GetLeaderOptions(Script *script, int *&mask)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &mask);
    SetResult(script, 0);
    if (SELF && SELF->leader)
        SetResult(script, SELF->leader->options & *mask);
}

FORCE_INLINE void GetPartnerOptions(Script *script, int *&mask)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &mask);
    SetResult(script, 0);
    if (SELF && SELF->partner)
        SetResult(script, SELF->partner->options & *mask);
}

FORCE_INLINE void StartOverlay(Script *script, int *&mode, int *&to, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &mode, &to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    if (SELF)
        Actor_StartOverlay(SELF, *length, *mode, -1, *to);
}

FORCE_INLINE void DisappearForAWhile(Script *script)
{
    if (SELF) {
        SELF->stateFlags |= ACTOR_STATE_INVISIBLE;
        Actor_StartFade(SELF, 1, 0xFFFFFF, 0x10);
        SELF->reappearDelay = 0x96;
    }
    script->pc += 1;
}

FORCE_INLINE void IsSafe(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->safeTime)
        SetResult(script, 1);
    script->pc += 1;
}

FORCE_INLINE void GetEnemyRank(Script *script)
{
    SetResult(script, 0);
    if (SELF)
        SetResult(script, EnemyId_GetRank(SELF->charaId, SELF->id));
    script->pc += 1;
}

FORCE_INLINE void StartPartnerOverlay(Script *script, int *&mode, int *&to, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &mode, &to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    if (SELF && SELF->partner)
        Actor_StartOverlay(SELF->partner, *length, *mode, -1, *to);
}

FORCE_INLINE void StartTint(Script *script, int *&mode, int *&from, int *&to, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &mode, &from);
    script->pc = Script_ReadOperand(script, script->pc, &to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    if (SELF)
        Actor_StartTint(SELF, *mode, *from, *to, *length);
}

FORCE_INLINE void GetLeaderStateFlags(Script *script, int *&mask)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &mask);
    SetResult(script, 0);
    if (SELF && SELF->leader)
        SetResult(script, SELF->leader->stateFlags & *mask);
}

FORCE_INLINE void PlayMotionFaded(Script *script, int *&motion, int *&mode)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &motion, &mode);
    if (SELF) {
        Actor_PlayMotion(SELF, *motion, *mode, 0.0f);
        SELF->motionSet->flags |= MOTION_SET_FADE;
    }
}

FORCE_INLINE void SetFollowerAction(Script *script, int *&action)
{
    Actor *follower;
    script->pc = Script_ReadOpOperand(script, script->pc, &action);
    if (SELF && (follower = Actor_FindByLeader(SELF))) {
        follower->secondaryAction = *action;
        follower->flags |= ACTOR_HAS_SECONDARY_ACTION;
    }
}

FORCE_INLINE void PlaceActor(Script *script, int *&kind, Vec3WA &position)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &kind);
    if (SELF) {
        Actor_ResolvePosition(SELF, *kind, &position, F(0), F(1), F(2));
        Actor_SetPosVec(SELF, &position);
    }
    script->pc += 3;
}

FORCE_INLINE void TurnActor(Script *script, int *&kind)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &kind);
    if (SELF) {
        float yaw = Actor_ResolveTurnAngle(SELF, *kind, F(0) * 0.017453292f);
        Actor_SetRotY(SELF, yaw);
    }
    script->pc += 1;
}

FORCE_INLINE void PlayMotionInMode(Script *script, int *&motion, int *&defaultMode)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &motion, &defaultMode);
    if (SELF) {
        if (SELF->motionMode == -1)
            Actor_PlayMotion(SELF, *motion, *defaultMode, 0.0f);
        else
            Actor_PlayMotion(SELF, *motion, SELF->motionMode, 0.0f);
    }
}

FORCE_INLINE void GetLeaderButtonsHeld(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->leader)
        SetResult(script, SELF->leader->buttons[0]);
    script->pc += 1;
}

FORCE_INLINE void GetLeaderButtonsPressed(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->leader)
        SetResult(script, SELF->leader->buttons[2]);
    script->pc += 1;
}

FORCE_INLINE void GetLeaderButtonsReleased(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->leader)
        SetResult(script, SELF->leader->buttons[3]);
    script->pc += 1;
}

FORCE_INLINE void GetLeaderButtonsHeldBefore(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->leader)
        script->res2 = script->res = SELF->leader->buttons[1];
    script->pc += 1;
}

FORCE_INLINE void SwitchMotion(Script *script, int *&motion, int *&mode)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &motion, &mode);
    Actor *actor = SELF;
    Model *model = &actor->model;
    if (actor) {
        float frame = model->frame;
        Actor_PlayMotion(actor, *motion, *mode, frame);
    }
}

FORCE_INLINE void SetMotionFade(Script *script, int *&fades)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &fades);
    if (SELF) {
        if (*fades)
            SELF->motionSet->flags |= MOTION_SET_FADE;
        else
            SELF->motionSet->flags &= ~MOTION_SET_FADE;
    }
}

FORCE_INLINE void CheckWallToPartner(Script *script, Vec3WA &from, Vec3WA &to, Vec3WA &normal, Vec3WA &hit)
{
    if (SELF) {
        if (SELF->partner) {
            Actor_GetPos(SELF, &from);
            GetPointAt(SELF->partner, 3, to, F(1), 0.0f, 0.0f);
            from.y += 0.5f;
            to.y += 0.5f;
            SetResult(script, CollisionGroup_RayCast((CollisionGroup *)BgField_GetCollisionList(), &from, &to,
                                  COLLISION_WALL, (Vec4A *)&hit, &normal, 0));
        } else {
            SetResult(script, 0);
        }
    }
    script->pc += 2;
}

FORCE_INLINE void StartAutoBattle(Script *script, int &result)
{
    result = 0;
    if (SELF)
        result = script->res = Actor_StartAutoBattle(SELF);
    script->res2 = result;
    script->pc += 1;
}

FORCE_INLINE void OpenNearbyTreasure(Script *script, int &opened)
{
    if (SELF) {
        FieldObj *fieldObj =
            FieldObj_FindNearest(&SELF->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, 0);
        if (fieldObj) {
            opened = AreaShape_RemoveGroup(fieldObj->id, 1);
            SetResult(script, opened);
            if (opened) {
                SELF->treasureCount++;
                SELF->aiEvents |= AI_EVENT_OPENED_TREASURE;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void RunAiScript(Script *script)
{
    if (SELF) {
        Actor_RunAiScript(SELF, (int *)AS_POINTER(SELF->floorScript), 0);
        Actor_TickCooldown(SELF);
    }
    script->pc += 1;
}

FORCE_INLINE void IsNearestTargetStronger(Script *script)
{
    SetResult(script, 0);
    if (SELF && SELF->nearestTarget && Actor_CompareLevel(SELF, SELF->nearestTarget) == 2)
        SetResult(script, 1);
    script->pc += 1;
}

FORCE_INLINE void PauseMotion(Script *script)
{
    int paused = script->pc[1];
    if (SELF)
        SetMotionPaused(SELF, paused != 0);
    script->pc += 2;
}

FORCE_INLINE void AttachCharaEffect(Script *script)
{
    if (SELF) {
        Actor *actor = SELF;
        if (actor->fx == 0) {
            int id = -1;
            id = GetCharaEffect(CharaId_GetBase(actor->id));
            if (id != -1)
                actor->fx = FieldEffect_Attach(actor, id, 0x385, EFFECT_ATTACH_FOLLOW_ACTOR, -1.0f);
        }
    }
    script->pc += 1;
}

FORCE_INLINE void FaceAlong(Vec3WA &delta, Vec3WA &from, Vec3WA &to)
{
    Sub(delta, to, from);
    from = delta;
    Normalize(delta, from);
    from = delta;
    float yaw = sceVfpuScalarAtan2(from.x, from.z);
    Actor_SetRotY(SELF, yaw);
}

// Vectors stay in the case: as locals of the helpers they change the stack order.
int *ScriptOp_Proc(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    float *speed;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Chara_InitCommon();
        script->pc += 1;
        break;
    case 1:
        Proc_UpdateInput();
        script->pc += 1;
        break;
    case 2:
        Proc_UpdateAnimations();
        script->pc += 1;
        break;
    case 3:
        Proc_UpdatePositions();
        script->pc += 1;
        break;
    case 4:
        Proc_UpdateCollisions();
        script->pc += 1;
        break;
    case 5:
        Proc_Render3D();
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Chara_LoadModel(*a, *b, *c, -1, -1, 1, 0, 1, 0, -1, 1, 0, 0, 0, 0);
        break;
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF)
            Chara_SetHp(SELF, *a);
        break;
    case 8:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF)
            Chara_SetMp(SELF, *a);
        break;
    case 9:
        script->res2 = SELF ? (script->res = Chara_GetHp(SELF)) : (script->res = 0);
        script->pc += 1;
        break;
    case 10:
        script->res2 = SELF ? (script->res = Chara_GetMp(SELF)) : (script->res = 0);
        script->pc += 1;
        break;
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF) {
            SELF->action = *a;
            SELF->currentAction = ACTION_NONE;
            SELF->flags |= ACTOR_RERUN_SCRIPT;
        }
        return 0;
    case 12:
        SetPrimaryAction(script, a);
        break;
    case 13:
        SetSecondaryAction(script, a);
        break;
    case 14:
        GetLeaderOptions(script, a);
        break;
    case 15:
        GetPartnerOptions(script, a);
        break;
    case 16:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF) {
            SELF->serial = GameState_NextSerial();
            SELF->f80 = *a;
        }
        break;
    case 17:
        StartOverlay(script, a, b, c);
        break;
    case 18:
        if (SELF)
            Actor_SetSpeedFixed(SELF, Actor_GetFieldSpeed(SELF));
        script->pc += 1;
        break;
    case 19:
        script->res2 =
            SELF ? (script->res = Item_GetScriptIndex(SELF->usedItemCategory, SELF->usedItemId)) : (script->res = 0);
        script->pc += 1;
        break;
    case 20:
        if (SELF)
            Actor_Reappear(SELF);
        script->pc += 1;
        break;
    case 21:
        DisappearForAWhile(script);
        break;
    case 22:
        IsSafe(script);
        break;
    case 23:
        GetEnemyRank(script);
        break;
    case 24:
        StartPartnerOverlay(script, a, b, c);
        break;
    case 25:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF)
            Actor_PlayActionSe(SELF, *a);
        break;
    case 26:
        StartTint(script, a, b, c, d);
        break;
    case 27:
        if (SELF)
            Player_UseItem(SELF->usedItemCategory, SELF->usedItemId);
        script->pc += 1;
        break;
    case 28:
        if (SELF)
            Player_UseSkill((void *)AS_POINTER(SELF->usedSkill), SELF->skillCost);
        script->pc += 1;
        break;
    case 29:
        GetLeaderStateFlags(script, a);
        break;
    case 50:
        PlayMotionFaded(script, a, b);
        break;
    case 51:
        if (!SELF)
            return 0;
        if (!(SELF->motionSet->flags & MOTION_SET_DONE))
            return 0;
        script->pc += 1;
        break;
    case 52:
        script->res2 = SELF ? (script->res = SELF->motionSet->flags & MOTION_SET_DONE) : (script->res = 0);
        script->pc += 1;
        break;
    case 53:
        SetFollowerAction(script, a);
        break;
    case 54:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, (int **)&speed);
        SetResult(script, 0);
        if (SELF) {
            switch (*a) {
            case 0: {
                float turn = Actor_GetStickTurn(SELF, 0) * 57.29578f;
                Actor_TurnToDeg(SELF, turn + Actor_GetYaw(SELF) * 57.29578f, *speed);
                SetResult(script, 1);
                break;
            }
            case 1: {
                if (SELF->nearestTarget) {
                    Vec3WA delta;
                    Vec3WA *inMemory = &delta;
                    Vec3WA position;
                    Vec3WA targetPosition;
                    Actor_GetPos(SELF, &position);
                    Actor_GetPos(SELF->nearestTarget, &targetPosition);
                    FaceAlong(delta, position, targetPosition);
                    SetResult(script, 1);
                }
                break;
            }
            case 2: {
                if (SELF->targetActor) {
                    Vec3WA targetPosition;
                    Actor_GetPos(SELF->targetActor, &targetPosition);
                    Actor_TurnTowardPosition(SELF, &targetPosition, *speed);
                    SetResult(script, 1);
                }
                break;
            }
            case 3: {
                Actor *actor = SELF->leader;
                if (actor && actor->nearestTarget) {
                    Vec3WA delta;
                    Vec3WA *inMemory = &delta;
                    Vec3WA position;
                    Vec3WA targetPosition;
                    Actor_GetPos(SELF, &position);
                    Actor_GetPos(actor->nearestTarget, &targetPosition);
                    FaceAlong(delta, position, targetPosition);
                    SetResult(script, 1);
                }
                break;
            }
            case 4: {
                if (SELF->leader) {
                    Vec3WA delta;
                    Vec3WA *inMemory = &delta;
                    Vec3WA position;
                    Vec3WA targetPosition;
                    Actor_GetPos(SELF, &position);
                    Actor_GetPos(SELF->leader, &targetPosition);
                    FaceAlong(delta, position, targetPosition);
                    SetResult(script, 1);
                }
                break;
            }
            case 5: {
                if (SELF->partner) {
                    Vec3WA targetPosition;
                    Actor_GetPos(SELF->partner, &targetPosition);
                    Actor_TurnTowardPosition(SELF, &targetPosition, *speed);
                    SetResult(script, 1);
                }
                break;
            }
            }
        }
        break;
    case 55:
        if (SELF) {
            if (!Actor_IsMoveDone(SELF))
                return 0;
        }
        script->pc += 1;
        break;
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (SELF)
            Actor_SetHands(SELF, *a, *b, 0);
        break;
    case 57: {
        Vec3WA position;
        PlaceActor(script, a, position);
        break;
    }
    case 58:
        TurnActor(script, a);
        break;
    case 59:
        PlayMotionInMode(script, a, b);
        break;
    case 60:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 61:
        script->res2 = SELF ? (script->res = SELF->buttons[0]) : (script->res = 0);
        script->pc += 1;
        break;
    case 62:
        script->res2 = SELF ? (script->res = SELF->buttons[2]) : (script->res = 0);
        script->pc += 1;
        break;
    case 63:
        script->res2 = SELF ? (script->res = SELF->buttons[3]) : (script->res = 0);
        script->pc += 1;
        break;
    case 64:
        script->res2 = SELF ? (script->res = SELF->buttons[1]) : (script->res = 0);
        script->pc += 1;
        break;
    case 65:
        GetLeaderButtonsHeld(script);
        break;
    case 66:
        GetLeaderButtonsPressed(script);
        break;
    case 67:
        GetLeaderButtonsReleased(script);
        break;
    case 68:
        GetLeaderButtonsHeldBefore(script);
        break;
    case 69:
        SwitchMotion(script, a, b);
        break;
    case 70:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (SELF)
            Actor_ShowWeapon(SELF, *a, *b);
        break;
    case 71:
        if (SELF)
            Actor_PlayMotion(SELF, -1, SkillData_Get18(SELF->usedSkill), 0.0f);
        script->pc += 1;
        break;
    case 72:
        script->res2 = SELF ? (script->res = SELF->usedSkill) : (script->res = 0);
        script->pc += 1;
        break;
    case 73:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (SELF)
            ActorMgr_RequestHidden(SELF, *a, *b);
        break;
    case 74:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF)
            SELF->firstLock = *a;
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (SELF)
            ActorMgr_RequestHidden(SELF, *a, *b);
        break;
    case 76:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SELF)
            SELF->secondLock = *a;
        break;
    case 77:
        SetMotionFade(script, a);
        break;
    case 96: {
        Vec3WA from;
        Vec3WA to;
        Vec3WA normal;
        Vec3WA hit;
        CheckWallToPartner(script, from, to, normal, hit);
        break;
    }
    case 100:
        StartAutoBattle(script, result);
        break;
    case 101:
        OpenNearbyTreasure(script, result);
        break;
    case 102:
        RunAiScript(script);
        break;
    case 103:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (SELF) {
            Actor *actor;
            int which;
            if (*a) {
                if (!SELF->partner)
                    break;
                which = *b;
                actor = SELF->partner;
            } else {
                which = *b;
                actor = SELF;
            }
            int amount = 0;
            switch (which) {
            case 0:
                amount = actor->fieldEffectId;
                break;
            case 1:
                amount = actor->fieldEffectGroup;
                break;
            }
            if (amount != -1) {
                Vec3WA position = actor->position;
                position.y += 0.35f;
                DungeonDamage_Show(&position, amount, -1, 0, *b);
            }
        }
        break;
    case 104:
        IsNearestTargetStronger(script);
        break;
    case 105:
        PauseMotion(script);
        break;
    case 106:
        AttachCharaEffect(script);
        break;
    case 107:
        if (SELF)
            SELF->speedScale = SELF->baseSpeedScale;
        script->pc += 1;
        break;
    case 108:
        if (SELF)
            SELF->speedScale = 1.0f;
        script->pc += 1;
        break;
    case 109:
        Chara_SetTaskEnabled(script->pc[1] != 0);
        script->pc += 2;
        break;
    }
    return script->pc;
}
