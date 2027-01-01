#include "game/ref.h"
#include "game/addr.h"
#include "game/script_context.h"
#include "game/angle_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/area_shape.h"
#include "game/vec_copy.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/actor_actions.h"
#include "game/field_scene_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/model_funcs.h"
#include "game/player_funcs.h"
#include "game/vec3_funcs.h"
#include "game/field_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/design_data_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/party_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/force_inline.h"
#include "game/chara_res_funcs.h"
#include "game/chara_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_context_funcs.h"
#include "game/sound_funcs.h"
#include "game/my_room_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/script_op_funcs.h"
#include "game/var_funcs.h"
#include "game/list_link_funcs.h"
#include "game/actor_flag_groups.h"
#include "game/actor_flags.h"
#include "game/chara_param_funcs.h"
#include "game/script_context_globals.h"
#include "game/save.h"
#include "game/game_state_funcs.h"
#include "game/design_parts.h"
#include "game/effect.h"
#include "game/field_obj.h"
#include "game/story_vars.h"
#include "game/actor_kinds.h"
#include "game/ai_events.h"
#include "game/actor_fade.h"
#include "game/chara_ids.h"

extern "C" {

void CharaPack_SetAliasById(int, int *);

void CharaPack_ReleaseByCharaId(int);

extern int g_ScriptPlayerId;
extern int g_ScriptServantId;
void CharaPack_SetPosition(int, Pos3W *);
void CharaPack_SetRotation(int, Pos3W *);
void CharaPack_SetBattleEnemyId(int, int);
void CharaPack_SetScriptMarker(int, int);
void CharaPack_ReleaseByKind(int);
unsigned char CharaPack_GetAltData(int);
void CharaPack_ResetBySecondaryId(int);
extern int g_SavedCostumePart2;
void CharaPack_RequestNew(Addr, int);

void CharaPack_SaveTransformById(int);
void CharaPack_UnloadByCharaId(int);
void CharaPack_ReloadByName(const void *);

#ifdef CCC_PORT
// Apple's processors pack arguments on the stack, so the sizes have to be those of the function.
void CharaPack_Spawn(
    int, int, int, int, int, Addr, bool, void *, int, int, int, int, int, bool, bool, bool, bool, bool, bool);
#else
void CharaPack_Spawn(int, int, int, int, int, Addr, int, void *, int, int, int, int, int, int, int, int, int, int, int);
#endif
}

FORCE_INLINE void SkipName(Script *script)
{
    int *text = script->pc;
    int size = strlen(script->str) + 1;
    script->pc = text + STRING_WORDS(size);
}

FORCE_INLINE Actor *ReadActor(Script *script)
{
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    return actor;
}

FORCE_INLINE void SkipGivenName(Script *script, const int *name)
{
    int *start = script->pc;
    int size = strlen((const char *)name) + 1;
    script->pc = start + STRING_WORDS(size);
}

FORCE_INLINE void SetResult(Script *script, Addr value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void FreeCharaData(int charaId)
{
    void *data = CharaData_Find(charaId);
    if (data)
        CharaData_Free((CharacterData *)data);
}

FORCE_INLINE void SkipOpAndName(Script *script)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + 1)) + 1;
    pc += STRING_WORDS(size) + 1;
    script->pc = pc;
}

// The operand pointers are shared by all ops; one set per op would make the stack frame larger.
FORCE_INLINE void FindActorByKind(Script *script, int *pc, int *&operand)
{
    script->pc = Script_ReadOpOperand(script, pc, &operand);
    int kind = *operand;
    Actor *actor = Actor_FindByKind(kind);
    SetResult(script, (Addr)actor);
}

FORCE_INLINE void SetFoundActorFlags(Script *script, int *pc, int *&address, int *&flags)
{
    script->pc = Script_ReadOpOperands2(script, pc, &address, &flags);
    Actor *actor = (Actor *)AS_POINTER(*address);
    if (actor)
        actor->flags |= *flags;
}

FORCE_INLINE void SetFoundActorPosition(Script *script, int *pc, int *&address)
{
    script->pc = Script_ReadOpOperand(script, pc, &address);
    Actor *actor = (Actor *)AS_POINTER(*address);
    if (actor) {
        const Pos3W *source = (Pos3W *)script->pc;
        Pos3W position;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        Actor_SetPosVec(actor, &position);
        actor->footprintDelay = 4;
    }
    script->pc += 3;
}

FORCE_INLINE void SetFoundActorYaw(Script *script, int *pc, int *&address)
{
    script->pc = Script_ReadOpOperand(script, pc, &address);
    Actor *actor = (Actor *)AS_POINTER(*address);
    Pos3W rotation;
    rotation.x = 0.0f;
    rotation.y = *(float *)script->pc * 0.017453292f;
    rotation.z = 0.0f;
    if (actor) {
        Actor_SetRotationVec(actor, &rotation);
        Actor_SyncLookAt(actor);
    }
    script->pc += 1;
}

FORCE_INLINE void SpawnNpcModel(Script *script, int *pc, int *&kind, int *&linkId, int *&levelArg)
{
    int shouldSpawn = 1;
    int level = 0;
    script->pc = Script_ReadOpOperands2(script, pc, &kind, &linkId);
    script->pc = Script_ReadOperand(script, script->pc, &levelArg);
    int charaId = Chara_FindIdByName((const char *)script->pc);
    if (CharaId_IsServant(charaId) && g_Save.servantId != charaId)
        shouldSpawn = 0;
    if (shouldSpawn) {
        level = *levelArg;
        if (level == -1)
            level = 1;
        Actor *actor = Chara_LoadModel(
            1, *kind, charaId, *linkId, CharaParam_FindIndex(charaId), 1, 0, level, 0, -1, 1, 0, 0, 0, 0);
        if (actor) {
            actor->flags |= ACTOR_USES_AI | ACTOR_NO_FIELD_COLLISION | ACTOR_IMMOVABLE | 1;
            if (g_GameState.flags & GAME_DUNGEON) {
                actor->flags &= ~ACTOR_NO_FIELD_COLLISION;
                if (CharaId_IsNpc(actor->id))
                    actor->flags |= 0x10000000;
            }
        }
    }
    SkipName(script);
}

FORCE_INLINE void TurnToActor(Script *script, int *pc)
{
    Pos3W targetPosition;
    float *turnSpeed;
    Actor *target = 0;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    target = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    SetResult(script, 0);
    if (target && actor) {
        Actor_GetPos(target, &targetPosition);
        int turning = Actor_TurnTowardPosition(actor, &targetPosition, *turnSpeed);
        SetResult(script, turning);
    }
}

FORCE_INLINE void MoveToPositionNameLast(Script *script, int *pc)
{
    Pos3W target;
    float *speed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&speed);
    const Pos3W *source = (Pos3W *)script->pc;
    target.x = source->x;
    target.y = source->y;
    target.z = source->z;
    script->pc += 3;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_MoveTo(actor, &target, *speed);
}

FORCE_INLINE void MoveToMarker(Script *script, int *pc, int *&markerId)
{
    float *speed;
    script->pc = Script_ReadOpOperands2(script, pc, &markerId, (int **)&speed);
    Actor *actor = ReadActor(script);
    if (!actor)
        return;
    DesignData *design = (DesignData *)BgField_GetDesign();
    if (!design)
        return;
    DesignMarker *marker = DesignData_FindStartMarker(design, *markerId);
    if (!marker)
        return;
    Actor_MoveTo(actor, &marker->position, *speed);
}

FORCE_INLINE void PlaceAtMarker(Script *script, int *pc, int *&operand)
{
    int mask = 0;
    script->pc = Script_ReadOpOperand(script, pc, &operand);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    int *base = script->pc;
    int count = strlen((const char *)base) + 1;
    count += 3;
    mask = ~3;
    script->pc = base + (count & mask) / 4;
    if (!actor)
        return;
    DesignData *design = (DesignData *)BgField_GetDesign();
    if (!design)
        return;
    int markerId = *operand;
    DesignMarker *marker = DesignData_FindStartMarker(design, markerId);
    if (!marker)
        return;
    Actor_SetPosVec(actor, &marker->position);
    Actor_SetRotY(actor, marker->rotation.y);
    Actor_UpdateGround(actor);
    Actor_SyncLookAt(actor);
    actor->moveFlags &= mask;
    actor->footprintDelay = 4;
    actor->moving = 0;
}

FORCE_INLINE void TurnToMarkerYaw(Script *script, int *pc, int *&markerId)
{
    float *turnSpeed;
    script->pc = Script_ReadOpOperands2(script, pc, &markerId, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    SetResult(script, 0);
    if (!actor)
        return;
    DesignData *design = (DesignData *)BgField_GetDesign();
    if (!design)
        return;
    DesignMarker *marker = DesignData_FindStartMarker(design, *markerId);
    if (!marker)
        return;
    int turning = Actor_TurnToRad(actor, marker->rotation.y, *turnSpeed);
    SetResult(script, turning);
}

FORCE_INLINE void SetAction(Script *script, int *pc, int *&action)
{
    script->pc = Script_ReadOpOperand(script, pc, &action);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_SetAction(actor, *action, 1);
    SkipName(script);
}

FORCE_INLINE void HideActor(Script *script, int *pc)
{
    Actor_ShowByName((const char *)(pc + 1), 0);
    SkipOpAndName(script);
}

FORCE_INLINE void ShowActor(Script *script, int *pc)
{
    Actor_ShowByName((const char *)(pc + 1), 1);
    SkipOpAndName(script);
}

FORCE_INLINE void SetHands(Script *script, int *pc, int *&side, int *&shape)
{
    script->pc = Script_ReadOpOperands2(script, pc, &side, &shape);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_SetHands(actor, *side, *shape, 0);
    SkipName(script);
}

FORCE_INLINE void SetHome(Script *script, int *pc, int *&kind)
{
    script->pc = Script_ReadOpOperand(script, pc, &kind);
    Actor *actor = Actor_FindByKind(*kind);
    if (actor) {
        actor->spawnPos.x = ((float *)script->pc)[0];
        actor->spawnPos.y = ((float *)script->pc)[1];
        actor->spawnPos.z = ((float *)script->pc)[2];
        actor->homeRange = ((float *)script->pc)[3];
    }
    script->pc += 4;
}

FORCE_INLINE void StartFade(Script *script, int *pc, int *&state, int *&color, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, pc, &state, &color);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_StartFade(actor, *state, *color, *length);
    SkipName(script);
}

FORCE_INLINE void GetDistanceToArea(Script *script, int *pc, int *&group, int *&radius)
{
    script->pc = Script_ReadOpOperands2(script, pc, &group, &radius);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (BgField_GetNavigation() && actor) {
        AreaShape *area = AreaShape_FindByGroup(*group);
        if (area) {
            Pos3W position;
            Actor_GetPos(actor, &position);
            int distance = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &position,
                               (const void *)AS_POINTER(*(int *)&area->shape)) -
                           *radius;
            SetResult(script, distance);
        } else {
            SetResult(script, 99999);
        }
    }
    SkipName(script);
}

FORCE_INLINE void SetIdleMotion(Script *script, int *pc, int *&motion)
{
    script->pc = Script_ReadOpOperand(script, pc, &motion);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor) {
        actor->motionMode = *motion;
        actor->primaryAction = ACTION_IDLE;
        actor->flags |= ACTOR_HAS_PRIMARY_ACTION;
    }
    SkipName(script);
}

FORCE_INLINE void SetStateFlags(Script *script, int *pc, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, pc, &flags);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->stateFlags |= *flags;
    SkipName(script);
}

FORCE_INLINE void ClearStateFlags(Script *script, int *pc, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, pc, &flags);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->stateFlags &= ~*flags;
    SkipName(script);
}

FORCE_INLINE void SetFlags(Script *script, int *pc, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, pc, &flags);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->flags |= *flags;
    SkipName(script);
}

FORCE_INLINE void ClearFlags(Script *script, int *pc, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, pc, &flags);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->flags &= ~*flags;
    SkipName(script);
}

FORCE_INLINE void ClearOptions(Script *script, int *pc, int *&options)
{
    script->pc = Script_ReadOpOperand(script, pc, &options);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->options &= ~*options;
    SkipName(script);
}

FORCE_INLINE void SetLookAtMode(Script *script)
{
    script->pc += 1;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (actor)
        Actor_SetLookAtMode(actor, *script->pc);
    script->pc += 1;
}

FORCE_INLINE void SetLookAtRange(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (actor)
        Actor_SetLookAtRange(actor, *(float *)script->pc);
    script->pc += 1;
}

FORCE_INLINE void LookAtMarker(Script *script)
{
    int markerId = 0;
    Actor *actor = 0;
    script->pc += 1;
    actor = ReadActor(script);
    markerId = *script->pc;
    script->pc += 1;
    if (!actor)
        return;
    DesignData *design = (DesignData *)BgField_GetDesign();
    if (!design)
        return;
    DesignMarker *marker = DesignData_FindStartMarker(design, markerId);
    if (!marker)
        return;
    Actor_LookAtPoint(actor, marker->position.x, marker->position.y, marker->position.z);
}

FORCE_INLINE void SetArriveDistance(Script *script, int *pc, int *&kind)
{
    script->pc = Script_ReadOpOperand(script, pc, &kind);
    Actor *actor = Actor_FindByKind(*kind);
    if (actor)
        actor->arriveDistance = *(float *)script->pc;
    script->pc += 1;
}

FORCE_INLINE void SelectFace(Script *script, int *pc, int *&face)
{
    script->pc = Script_ReadOpOperand(script, pc, &face);
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_SelectFace(actor, *face);
}

FORCE_INLINE void AttachArea(Script *script, int *pc, int *&markerId)
{
    script->pc = Script_ReadOpOperand(script, pc, &markerId);
    Actor *actor = ReadActor(script);
    if (!actor)
        return;
    DesignMarker *marker = DesignData_FindMarkerByData((DesignData *)BgField_GetDesign(), *markerId);
    if (!marker)
        return;
    AreaShape *area = AreaShape_FindByShape(marker);
    if (area)
        area->owner = actor;
    Actor_GetPos(actor, (Pos3W *)marker);
}

FORCE_INLINE void ShowWeapon(Script *script, int *pc, int *&weapon, int *&show)
{
    script->pc = Script_ReadOpOperands2(script, pc, &weapon, &show);
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_ShowWeapon(actor, *weapon, *show);
}

FORCE_INLINE void ResumeAllActors(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *node;
        ActorLink *list = &g_ActorMgr[i].node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            if (actor->flags & (0x80000 | ACTOR_PLAYING_FIXED_MOTION)) {
                actor->flags &= ~(0x80000 | ACTOR_PLAYING_FIXED_MOTION);
                actor->primaryAction = ACTION_IDLE;
                actor->flags |= ACTOR_HAS_PRIMARY_ACTION;
                actor->motionSet->flags &= ~MOTION_SET_LOOP;
                Actor_SetMotionBlend(actor, 0.16f);
            }
            actor->flags &= ~ACTOR_NO_DISTANCE_FADE;
            Actor_ResumeLookAt(actor);
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SaveReturnPlaces(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            Actor_GetPos(actor, &(*&actor->returnPos));
            actor->returnPitch = 0.0f;
            actor->returnYaw = Actor_GetYaw(actor);
            actor->returnRoll = 0.0f;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void TurnAllToReturnYaw(Script *script, int *pc)
{
    float *turnSpeed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            if ((actor->flags & 0x11) == 0x11) {
                if (Actor_TurnToRad(actor, actor->returnYaw, *turnSpeed))
                    Actor_SetAction(actor, ACTION_TURN_SCRIPTED, 0);
                else
                    Actor_SetAction(actor, ACTION_IDLE, 0);
                Actor_SetMotionBlend(actor, 0.16f);
                actor->flags &= ~0x10;
            }
        }
    }
}

FORCE_INLINE void StartLookAtMode(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (actor)
        Actor_StartLookAtMode(actor, *script->pc);
    script->pc += 1;
}

FORCE_INLINE void LookAtActor(Script *script)
{
    script->pc += 1;
    Actor *target = 0;
    Actor *actor = ReadActor(script);
    target = ReadActor(script);
    if (!actor || !target)
        return;
    Pos3W head, headCopy;
    Pos3W *out = &headCopy;
    Actor_GetHeadPos(target, &head);
    Vec3_Copy((Vec3 *)out, (Vec3 *)&head);
    Actor_LookAtActor(actor, out, target->id);
}

FORCE_INLINE void TurnToActorOutOfView(Script *script, int *pc)
{
    Actor *target = 0;
    float *turnSpeed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    target = ReadActor(script);
    if (!target || !actor)
        return;
    Vec3WA toTarget;
    Vec3WA position, targetPosition;
    Actor_GetPos(actor, &position);
    Actor_GetPos(target, &targetPosition);
    Vec3_Sub(&targetPosition, (Vec3 *)&toTarget, &position);
    position = toTarget;
    float angle = Angle_AbsDiffRad(sceVfpuScalarAtan2(position.x, position.z), actor->returnYaw);
    SetResult(script, 0);
    if (fabs(angle) > 1.0471976f) {
        int turning = Actor_TurnTowardPosition(actor, &targetPosition, *turnSpeed);
        SetResult(script, turning);
    }
}

FORCE_INLINE void StartLookAtActor(Script *script)
{
    script->pc += 1;
    Actor *target = 0;
    Actor *actor = ReadActor(script);
    target = ReadActor(script);
    if (!actor || !target)
        return;
    Pos3W head, headCopy;
    Pos3W *out = &headCopy;
    Actor_GetHeadPos(target, &head);
    Vec3_Copy((Vec3 *)out, (Vec3 *)&head);
    Actor_StartLookAtActor(actor, out, target->id);
}

FORCE_INLINE void EnableLookPitch(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_EnableLookPitch(actor);
}

FORCE_INLINE void DisableLookPitch(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_DisableLookPitch(actor);
}

FORCE_INLINE void EnableLookYaw(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_EnableLookYaw(actor);
}

FORCE_INLINE void DisableLookYaw(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_DisableLookYaw(actor);
}

FORCE_INLINE void ClearLookAtHold(Script *script)
{
    script->pc += 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_ClearLookAtHold(actor);
}

FORCE_INLINE void SetLookAtHold(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_SetLookAtHold(actor);
}

FORCE_INLINE void EnableLookBody(Script *script, int *pc)
{
    script->pc = 1 + pc;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_EnableLookBody(actor);
}

FORCE_INLINE void DisableLookBody(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_DisableLookBody(actor);
}

FORCE_INLINE void DisableLookAt(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_DisableLookAt(actor);
}

FORCE_INLINE void EnableLookAt(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_EnableLookAt(actor);
}

FORCE_INLINE void SetAiGoal(Script *script, int *pc, int *&kind)
{
    script->pc = Script_ReadOpOperand(script, pc, &kind);
    Actor *actor = Actor_FindByKind(*kind);
    if (actor)
        actor->aiGoal = *script->pc;
    script->pc += 1;
}

FORCE_INLINE void SetBlinkMode(Script *script, int *pc, int *&mode)
{
    script->pc = Script_ReadOpOperand(script, pc, &mode);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_SetBlinkMode(actor, *mode);
    SkipName(script);
}

FORCE_INLINE void SetRespawnEvent(Script *script, int *pc, int *&operand, int *&event)
{
    script->pc = Script_ReadOpOperands2(script, pc, &operand, &event);
    int kind = *operand;
    Actor *actor = Actor_FindByKind(kind);
    if (actor)
        actor->respawnEvent = *event;
}

FORCE_INLINE void SetAiEvents(Script *script, int *pc, int *&events)
{
    script->pc = Script_ReadOpOperand(script, pc, &events);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->aiEvents |= *events;
    SkipName(script);
}

FORCE_INLINE void ClearAiEvents(Script *script, int *pc, int *&events)
{
    script->pc = Script_ReadOpOperand(script, pc, &events);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        actor->aiEvents &= ~*events;
    SkipName(script);
}

FORCE_INLINE void SetContextActor(Script *script, int *pc)
{
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    int *name;
    if (actor) {
        ScriptContext_SetActor(actor);
        pc = script->pc;
        name = pc + 1;
    } else {
        ScriptContext_SetActor(0);
        pc = script->pc;
        name = pc + 1;
    }
    int size = strlen((const char *)name) + 1;
    pc += STRING_WORDS(size) + 1;
    script->pc = pc;
}

FORCE_INLINE void TurnToCurrentTrigger(Script *script, int *pc)
{
    float *turnSpeed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    AreaShape *area = (AreaShape *)AreaShape_FindById((int)FieldTrigger_GetCurrentId());
    SetResult(script, 0);
    if (!area || !actor)
        return;
    int turning = Actor_TurnTowardPosition(actor, &area->shape->position, *turnSpeed);
    SetResult(script, turning);
}

FORCE_INLINE void SetParamLevel(Script *script, int *pc, int *&charaId)
{
    script->pc = Script_ReadOpOperand(script, pc, &charaId);
    Actor *actor = ReadActor(script);
    if (actor)
        Chara_SetCharaId(actor, *charaId);
}

FORCE_INLINE void SuspendAllLookAt(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            if (node->actor)
                Actor_SuspendLookAt(node->actor);
        }
    }
    script->pc += 1;
}

FORCE_INLINE void ClearFollow(Script *script, int *pc)
{
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    if (actor)
        Actor_ClearFollow(actor);
}

FORCE_INLINE void FollowPath(Script *script, int *pc)
{
    int *pathName = 0;
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    pathName = script->pc;
    int nameSize = strlen((const char *)(pathName + 1)) + 1;
    pathName += STRING_WORDS(nameSize) + 1;
    script->pc = pathName;
    int pathSize = strlen(script->str) + 1;
    script->pc = pathName + STRING_WORDS(pathSize);
    if (actor)
        Actor_FollowFieldPath(actor, (const char *)pathName, *(float *)script->pc, script->pc[1]);
    script->pc += 2;
}

FORCE_INLINE void PlaceAtPosition(Script *script, int *pc)
{
    int mask = 0;
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    pc = script->pc;
    int size = strlen((const char *)(pc + 1)) + 1;
    size += 3;
    mask = ~3;
    pc += (size & ~3) / 4 + 1;
    script->pc = pc;
    if (actor) {
        Pos3W position;
        const Pos3W *source = (Pos3W *)script->pc;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        Actor_SetPosVec(actor, &position);
        Actor_SetRotY(actor, ((float *)script->pc)[3] * 0.017453292f);
        Actor_UpdateGround(actor);
        Actor_SyncLookAt(actor);
        actor->moveFlags &= mask;
        actor->footprintDelay = 4;
        actor->moving = 0;
    }
    script->pc += 4;
}

FORCE_INLINE void MoveToPosition(Script *script, int *pc)
{
    float *speed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&speed);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (actor) {
        const Pos3W *source = (Pos3W *)script->pc;
        Pos3W target;
        target.x = source->x;
        target.y = source->y;
        target.z = source->z;
        Actor_MoveTo(actor, &target, *speed);
    }
    script->pc += 3;
}

FORCE_INLINE void TurnToYaw(Script *script, int *pc)
{
    float *yaw;
    float *turnSpeed;
    script->pc = Script_ReadOpOperands2(script, pc, (int **)&yaw, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    SetResult(script, 0);
    if (!actor)
        return;
    int turning = Actor_TurnToRad(actor, *yaw * 0.017453292f, *turnSpeed);
    SetResult(script, turning);
}

FORCE_INLINE void MoveByOffset(Script *script, int *pc)
{
    float *speed;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&speed);
    Actor *actor = ReadActor(script);
    if (actor) {
        const Pos3W *offset = (Pos3W *)script->pc;
        Pos3W target;
        target.x = offset->x;
        target.y = offset->y;
        target.z = offset->z;
        Vec3_AddTo((Vec3W *)&target, (Vec3W *)&actor->position);
        Actor_MoveTo(actor, &target, *speed);
    }
    script->pc += 3;
}

FORCE_INLINE void TurnByAngle(Script *script, int *pc)
{
    float *angle;
    float *turnSpeed;
    script->pc = Script_ReadOpOperands2(script, pc, (int **)&angle, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    SetResult(script, 0);
    if (!actor)
        return;
    int turning = Actor_TurnToRad(actor, Actor_GetYaw(actor) + *angle * 0.017453292f, *turnSpeed);
    SetResult(script, turning);
}

FORCE_INLINE void TurnToMarker(Script *script, int *pc, int *&markerId)
{
    float *turnSpeed;
    script->pc = Script_ReadOpOperands2(script, pc, &markerId, (int **)&turnSpeed);
    Actor *actor = ReadActor(script);
    DesignData *design = (DesignData *)BgField_GetDesign();
    SetResult(script, 0);
    if (!design || !actor)
        return;
    DesignMarker *marker = DesignData_FindStartMarker(design, *markerId);
    if (!marker)
        return;
    SetResult(script, Actor_TurnTowardPosition(actor, &marker->position, *turnSpeed));
}

FORCE_INLINE void SendAiEvent(Script *script, int *pc, int *&eventId)
{
    script->pc = Script_ReadOpOperand(script, pc, &eventId);
    Actor *actor = ReadActor(script);
    if (actor) {
        actor->aiEvents |= AI_EVENT_FROM_SCRIPT;
        actor->aiEventId = *eventId;
    }
}

FORCE_INLINE void SetPatrolPoint(Script *script, int *pc, int *&point)
{
    script->pc = Script_ReadOpOperand(script, pc, &point);
    Actor *actor = ReadActor(script);
    if (actor)
        actor->patrolPoint = *point;
}

FORCE_INLINE void MakePartners(Script *script, int *pc)
{
    Actor *master = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    Actor *partner = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (!master || !partner)
        return;
    master->partner = partner;
    partner->leader = master;
    master->flags |= ACTOR_IS_MASTER;
    // Original bug: this flag belongs to the partner.
    master->flags |= ACTOR_IS_PARTNER;
}

FORCE_INLINE void PlaceAtReturn(Script *script, int *pc)
{
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    if (actor) {
        Actor_SetPosVec(actor, &(*&actor->returnPos));
        Actor_SetRotY(actor, actor->returnYaw);
        actor->footprintDelay = 4;
    }
}

FORCE_INLINE void SetHair(Script *script, int *pc, int *&hair, int *&show)
{
    script->pc = Script_ReadOpOperands2(script, pc, &hair, &show);
    Actor *actor = ReadActor(script);
    if (actor)
        Actor_SetHair(actor, *hair, *show);
}

FORCE_INLINE void IsPartyDown(Script *script)
{
    Actor *actor = (Actor *)Party_IsDown();
    SetResult(script, (Addr)actor);
    script->pc += 1;
}

FORCE_INLINE void StartFadeFrom(Script *script, int *pc, int *&state, int *&from, int *&to, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, pc, &state, &from);
    script->pc = Script_ReadOperand(script, script->pc, &to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_StartFadeFrom(actor, *state, *from, *to, *length);
    SkipName(script);
}

FORCE_INLINE void RespawnServant(Script *script)
{
    int charaId = g_Save.servantId;
    if (charaId != -1) {
        Addr paramIndex = CharaParam_FindIndex(charaId);
        void *param = g_Save.servantParam;
        Actor *servant = Actor_FindById(charaId);
        if (servant)
            Chara_ReleaseResources(servant, 1);
        FreeCharaData(charaId);
        CharaPack_ReleaseByCharaId(charaId);
        CharaPack_Spawn(
            0, 1, charaId, 1, -1, paramIndex, 1, param, 1, 1, g_Save.servantCostume, 1, -1, 0, 0, 0, 0, 0, 0);
    }
    script->pc += 1;
}

FORCE_INLINE void StartTint(Script *script, int *pc, int *&mode, int *&from, int *&to, int *&length)
{
    script->pc = Script_ReadOpOperands2(script, pc, &mode, &from);
    script->pc = Script_ReadOperand(script, script->pc, &to);
    script->pc = Script_ReadOperand(script, script->pc, &length);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_StartTint(actor, *mode, *from, *to, *length);
    SkipName(script);
}

FORCE_INLINE void SpawnNpcPack(Script *script, int *pc)
{
    int kind = pc[2];
    int linkId = pc[4];
    int modelLevel = pc[6];
    int costume = pc[8];
    int flag = pc[10];
    script->pc += 11;
    int charaId = Chara_FindIdByName((const char *)script->pc);
    int shouldSpawn = 1;
    if (CharaId_IsServant(charaId) && g_Save.servantId != charaId)
        shouldSpawn = 0;
    int level = modelLevel;
    if (shouldSpawn) {
        int async = flag != 0;
        if (modelLevel == -1)
            level = 1;
        if (g_ScriptContext.spawnVariant < 0) {
            CharaPack_Spawn(1, kind, charaId, 4, linkId, CharaParam_FindIndex(charaId), 1, 0, level, 0, costume, 1, -1,
                0, 0, 0, 0, 0, (unsigned char)async);
        } else {
            CharaPack_Spawn(1, kind, charaId, 4, linkId, CharaParam_FindIndex(charaId), 1, 0, level, 0, costume,
                g_ScriptContext.spawnVariant, -1, 0, 0, 0, 0, 0, (unsigned char)async);
            g_ScriptContext.spawnVariant = -1;
        }
    }
    SkipName(script);
}

FORCE_INLINE void SpawnPartyPacks(Script *script, int *pc)
{
    int side = pc[2];
    int markerId = pc[4];
    int playerId = pc[6];
    int givenServantId = pc[8];
    int givenOutfit = pc[10];
    int servantSlot;
    int servantId, outfit, costume;
    int givenCostume = pc[12];
    script->pc += 13;
    void *playerParam = 0;
    int async = 0;
    void *servantParam = 0;
    int playerSlot;
    if (!side) {
        playerId = g_Save.playerId;
        servantId = g_Save.servantId;
        playerParam = &g_Save.masterId;
        servantParam = &g_Save.servantParam;
        outfit = g_Save.playerOutfit;
        costume = g_Save.servantCostume;
        playerSlot = 0;
        int second = 1;
        servantSlot = second;
    } else {
        servantId = givenServantId;
        costume = givenCostume;
        outfit = givenOutfit;
        servantSlot = 3;
        playerSlot = 2;
        if (playerId != -1)
            g_ScriptPlayerId = playerId;
        if (servantId != -1)
            g_ScriptServantId = servantId;
        async = 1;
    }
    Addr playerIndex = CharaParam_FindIndex(playerId);
    Addr servantIndex = CharaParam_FindIndex(servantId);
    if (playerId != -1) {
        FieldScene *fieldScene = (FieldScene *)Field_Get();
        if (!fieldScene) {
            CharaPack_Spawn(side, side * 2, playerId, playerSlot, -1, playerIndex, 1, playerParam, 1, 1, outfit, 1,
                markerId, 0, 0, 0, 0, 0, async);
        } else if (FieldScene_GetAreaId(fieldScene) == 0x45) {
            CharaPack_Spawn(side, 2 * side, playerId, playerSlot, -1, playerIndex, 1, playerParam, 1, 1, outfit, 2,
                markerId, 0, 0, 0, 0, 0, async);
        } else {
            CharaPack_Spawn(side, 2 * side, playerId, playerSlot, -1, playerIndex, 1, playerParam, 1, 1, outfit, 1,
                markerId, 0, 0, 0, 0, 0, async);
        }
    }
    if (servantId != -1) {
        CharaPack_Spawn(side, side * 2 + 1, servantId, servantSlot, -1, servantIndex, 1, servantParam, 1, 1, costume, 1,
            -1, 0, 0, 0, 0, 0, async);
    }
}

FORCE_INLINE void SetScale(Script *script, int *pc)
{
    float scale = *(float *)(pc + 1);
    int *name = pc + 2;
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor)
        Actor_SetScale(actor, scale);
    script->pc += 2;
    SkipGivenName(script, name);
}

FORCE_INLINE void PlayMotionRange(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(size);
    int *args = script->pc;
    int motion = args[1];
    float speed = ((float *)args)[2];
    float start = ((float *)args)[3];
    float end = ((float *)args)[4];
    int loop = args[5];
    float blend = ((float *)args)[6];
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor)
        MotionSet_PlayRange(actor->motionSet, -1, motion, 1, loop, 0, start, end, speed, blend);
    script->pc += 7;
}

FORCE_INLINE void SetNoCollide(Script *script, int *pc)
{
    int noCollide = pc[2];
    script->pc = pc + 3;
    Actor_SetNoCollideByName((const char *)script->pc, noCollide);
    SkipName(script);
}

FORCE_INLINE void SetEyeTexture(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen(script->str + 4) + 1;
    script->pc = pc + STRING_WORDS(size);
    int texture = script->pc[1];
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor) {
        Actor_SetEyeTexture(actor, texture);
        Actor_UpdateFaceTextures(actor);
    }
    script->pc += 2;
}

FORCE_INLINE void SetMouthTexture(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen(script->str + 4) + 1;
    script->pc = pc + STRING_WORDS(size);
    int texture = script->pc[1];
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor) {
        Actor_SetMouthTexture(actor, texture);
        Actor_UpdateFaceTextures(actor);
    }
    script->pc += 2;
}

FORCE_INLINE void StartOverlay(Script *script, int *pc)
{
    int length = pc[2];
    int mode = pc[4];
    int from = pc[6];
    int to = pc[8];
    script->pc = pc + 9;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_StartOverlay(actor, length, mode, from, to);
    SkipName(script);
}

FORCE_INLINE void ChangeOutfit(Script *script, int *pc)
{
    int outfit = pc[2];
    Actor *actor = Actor_FindByName((const char *)(pc + 3));
    if (actor) {
        int group = actor->group;
        int kind = actor->kind;
        int charaId = actor->id;
        int linkId = actor->linkId;
        Addr paramIndex = CharaParam_FindIndex(charaId);
        int slot = -1;
        void *param = 0;
        Pos3W position, rotation;
        Vec3_CopyIfSet(&position, Actor_BackupPos(actor));
        Vec3_CopyIfSet(&rotation, Actor_GetRotation(actor));
        Chara_ReleaseResources(actor, 1);
        FreeCharaData(charaId);
        if (kind == ACTOR_KIND_PLAYER) {
            param = &g_Save.masterId;
            g_Save.playerOutfit = outfit;
            slot = 0;
        } else if (kind == ACTOR_KIND_SERVANT) {
            param = g_Save.servantParam;
            g_Save.servantCostume = outfit;
            slot = 1;
        } else if (kind == ACTOR_KIND_RIVAL_MASTER) {
            slot = 2;
        } else if (kind == ACTOR_KIND_RIVAL_SERVANT) {
            slot = 3;
        } else if (kind >= ACTOR_KIND_OTHER) {
            slot = 4;
        }
        CharaPack_ReleaseByCharaId(charaId);
        CharaPack_Spawn(
            group, kind, charaId, slot, linkId, paramIndex, 1, param, 1, 1, outfit, 1, -1, 0, 0, 0, 0, 0, 0);
        CharaPack_SetPosition(kind, &position);
        CharaPack_SetRotation(kind, &rotation);
    }
    script->pc += 3;
    SkipName(script);
}

FORCE_INLINE void TurnToPosition(Script *script, int *pc)
{
    float x = ((float *)pc)[1];
    float y = ((float *)pc)[2];
    float z = ((float *)pc)[3];
    float turnSpeed = ((float *)pc)[4];
    int *name = pc + 5;
    script->pc = name;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipGivenName(script, name);
    if (actor) {
        Pos3W target;
        Vec3_Set((Vec3 *)&target, x, y, z);
        Actor_TurnTowardPosition(actor, &target, turnSpeed);
    }
}

FORCE_INLINE void LookAtPosition(Script *script, int *pc, Actor *noActor)
{
    float x = ((float *)pc)[2];
    float y = ((float *)pc)[4];
    float z = ((float *)pc)[6];
    if (Actor_FindByName((const char *)(pc + 7)))
        // Original bug: noActor is always 0; the actor found above is meant.
        Actor_LookAtPoint(noActor, x, y, z);
    script->pc += 7;
    SkipName(script);
}

FORCE_INLINE void LookAtActorPosition(Script *script, int *pc, Actor *noActor)
{
    int *name = pc + 1;
    int size = strlen(script->str + 4) + 1;
    pc += STRING_WORDS(size) + 1;
    script->pc = pc;
    Actor *actor = Actor_FindByName((const char *)name);
    Actor *target = Actor_FindByName((const char *)pc);
    if (actor && target) {
        Vec3WA *position = Actor_BackupPos(target);
        // Original bug: noActor is always 0; actor is meant.
        Actor_LookAtPoint(noActor, position->x, position->y, position->z);
    }
    SkipName(script);
}

FORCE_INLINE void PlacePartyAtMarker(Script *script, int *pc)
{
    int markerId = pc[2];
    script->pc = pc + 3;
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor) {
        DesignData *design = (DesignData *)BgField_GetDesign();
        if (design) {
            DesignMarker *marker = DesignData_FindStartMarker(design, markerId);
            if (marker) {
                Actor_SetPosVec(actor, &marker->position);
                Actor_SetRotY(actor, marker->rotation.y);
                if (actor->partner) {
                    float yaw = Actor_GetYaw(actor);
                    Pos3W behind;
                    Actor_GetPos(actor, &behind);
                    behind.x -= sinf(yaw) * 1.5f;
                    behind.z -= cosf(yaw) * 1.5f;
                    Actor_SetPosVec(actor->partner, &behind);
                    Actor_SetRotY(actor->partner, yaw);
                }
            }
        }
    }
    SkipName(script);
}

FORCE_INLINE void PlaceNearActor(Script *script, int *pc)
{
    float x = ((float *)pc)[1];
    float y = ((float *)pc)[2];
    float z = ((float *)pc)[3];
    float yaw = ((float *)pc)[4];
    int *name = pc + 5;
    script->pc = name;
    SkipName(script);
    int *otherName = script->pc;
    Actor *actor = Actor_FindByName((const char *)name);
    Actor *other = Actor_FindByName((const char *)otherName);
    if (actor && other) {
        Pos3W position;
        position.x = Actor_BackupPos(other)->x + x;
        position.y = Actor_BackupPos(other)->y + y;
        position.z = Actor_BackupPos(other)->z + z;
        Actor_SetPosVec(actor, &position);
        Pos3W rotation(0.0f, yaw * 0.017453292f, 0.0f);
        Actor_SetRotationVec(actor, &rotation);
    }
    SkipName(script);
}

FORCE_INLINE void SetDeathTextures(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(size);
    int textures = script->pc[1];
    script->pc += 2;
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor)
        Chara_SetDeathTextures(actor->textures, textures);
}

FORCE_INLINE void SpawnNpcPackOnce(Script *script, int *pc)
{
    int kind = pc[1];
    int linkId = pc[2];
    int level = pc[3];
    int costume = pc[4];
    int variant = pc[5];
    script->pc = pc + 6;
    int charaId = Chara_FindIdByName((const char *)script->pc);
    if (!Actor_FindByKind(kind)) {
        int shouldSpawn = 1;
        if (CharaId_IsServant(charaId) && g_Save.servantId != charaId)
            shouldSpawn = 0;
        if (shouldSpawn) {
            if (level == -1)
                level = 1;
            if (variant < 1)
                variant = 1;
            CharaPack_Spawn(1, kind, charaId, 4, linkId, CharaParam_FindIndex(charaId), 1, 0, level, 0, costume,
                variant, -1, 0, 0, 0, 0, 0, 1);
        }
    }
    SkipName(script);
}

FORCE_INLINE void ReleaseUnusedActor(Script *script, int *pc)
{
    int kind = pc[1];
    script->pc = pc + 2;
    Actor *actor = Actor_FindByKind(kind);
    if (!actor)
        return;
    int charaId = actor->id;
    int modelVariant = Actor_GetModelVariant(actor);
    int variant = Actor_GetVariant(actor);
    Chara_ReleaseResources(actor, 1);
    if (Actor_FindByIdVariant(charaId, modelVariant, variant))
        return;
    CharacterData *data = (CharacterData *)CharaData_FindExact(charaId, variant, modelVariant);
    if (!data)
        return;
    CharaData_Free(data);
    CharaPack_ReleaseByKind(kind);
}

FORCE_INLINE void ReplaceActor(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen((const char *)name) + 1;
    Actor *actor;
    script->pc = pc + STRING_WORDS(size);
    int costume = script->pc[1];
    int variant = script->pc[2];
    script->pc += 3;
    actor = Actor_FindByName((const char *)name);
    if (actor) {
        int scriptEntry = actor->scriptEntry;
        int group = actor->group;
        int kind = actor->kind;
        int charaId = actor->id;
        int linkId = actor->linkId;
        Addr paramIndex = CharaParam_FindIndex(charaId);
        int level = Chara_GetLevel(actor);
        unsigned char async = actor->async;
        Pos3W position, rotation;
        REF(Effect) effects[36];
        int effectCount;
        int i;
        unsigned char hasAltData;
        int modelVariant;
        int oldVariant;
        int inEvent;
        Actor *replacement;
        Vec3_CopyIfSet(&position, Actor_BackupPos(actor));
        Vec3_CopyIfSet(&rotation, Actor_GetRotation(actor));
        int slot = -1;
        void *param = 0;
        effectCount = 0;
        memset(effects, 0, sizeof(effects));
        for (i = 0; i < FieldEffect_CountByActor((const char *)name); i++) {
            effects[effectCount] = FieldEffect_GetByActor((const char *)name, i);
            effectCount++;
        }
        hasAltData = CharaPack_GetAltData(charaId);
        modelVariant = Actor_GetModelVariant(actor);
        oldVariant = Actor_GetVariant(actor);
        Chara_ReleaseResources(actor, 1);
        FreeCharaData(charaId);
        int servantKind = ACTOR_KIND_SERVANT;
        int actorKind = kind;
        if (kind == ACTOR_KIND_PLAYER) {
            param = &g_Save.masterId;
            Var_Set(VAR_PLAYER_OUTFIT, costume);
            slot = 0;
        } else if (actorKind == servantKind) {
            param = g_Save.servantParam;
            Var_Set(VAR_SERVANT_COSTUME, costume);
            slot = 1;
        } else if (kind == ACTOR_KIND_RIVAL_MASTER) {
            slot = 2;
        } else if (kind == ACTOR_KIND_RIVAL_SERVANT) {
            slot = 3;
        } else if (kind >= ACTOR_KIND_OTHER)
            slot = 4;
        if (variant < 1)
            variant = 1;
        else if (variant > 4)
            variant = 4;
        else
            variant = variant;
        void *event = (void *)Event_Get();
        inEvent = 0;
        if (event)
            inEvent = 1;
        CharaPack_ResetBySecondaryId(charaId);
        CharaPack_Spawn(group, kind, charaId, slot, linkId, paramIndex, 1, param, level, 0, costume, variant, -1, 0, 0,
            inEvent, 0, 0, async);
        replacement = Actor_FindByName((const char *)name);
        if (replacement) {
            int j;
            for (j = 0; j < effectCount; j++)
                effects[j]->target = replacement;
            Actor_SetPosVec(replacement, &position);
            Actor_SetRotationVec(replacement, &rotation);
            Actor_SetScriptEntry(replacement, scriptEntry);
            void *event = (void *)Event_Get();
            if (event) {
                if (!hasAltData)
                    Event_AddActorRestore((Event *)event, charaId, modelVariant, oldVariant);
                Event_AttachMotions((Event *)event, replacement);
            }
        }
    }
}

FORCE_INLINE void PlaceServantNearPlayer(Script *script)
{
    Actor *player = Actor_FindByName("player");
    Actor *servant = Actor_FindByName("servant");
    int angle = script->pc[1];
    if (player && servant) {
        Pos3W unitForward, offset, backward, position, rotation, forward;
        Mat4 turn;
        Pos3W servantPosition;
        Vec3_CopyIfSet(&position, Actor_BackupPos(player));
        Vec3_CopyIfSet(&rotation, Actor_GetRotation(player));
        Vec3_Set((Vec3 *)&forward, 0.0f, 0.0f, 1.0f);
        Vec3_Normalize(&forward, (Vec3 *)&unitForward);
        Mat4_Identity(&turn);
        Mat4_RotateY(&turn, rotation.y);
        Mat4_RotateY(&turn, (float)angle * 3.1415927f / 180.0f);
        Vec3_Transform((Vec3 *)&forward, &turn, (Vec3 *)&forward);
        float distance = 0.84f;
        Pos3W *result = &servantPosition;
        Vec3_Scale(&forward, (Vec3 *)&backward, -1.0f);
        Vec3_Scale(&backward, (Vec3 *)&offset, distance);
        Vec3_Add(&position, (Vec3 *)result, &offset);
        Actor_SetPosVec(servant, result);
        Actor_SetRotationVec(servant, &rotation);
    }
    script->pc += 2;
}

FORCE_INLINE void RequestSubMap(Script *script, int *pc, int *&operand, Pos3W &servantPosition, Pos3W &servantRotation)
{
    script->pc = Script_ReadOpOperand(script, pc, &operand);
    int fieldId = *operand;
    int servantId = g_Save.servantId;
    if (servantId != -1) {
        Actor *servant = Actor_FindById(servantId);
        if (servant) {
            Pos3W copy;
            Vec3_CopyIfSet(&copy, Actor_BackupPos(servant));
            servantPosition = copy;
            Vec3_CopyIfSet(&copy, Actor_GetRotation(servant));
            servantRotation = copy;
            Model_DeleteTextures(&servant->model);
            Chara_ReleaseResources(servant, 1);
        }
        FreeCharaData(servantId);
        CharaPack_ReleaseByCharaId(servantId);
    }
    MyRoom *myRoom = (MyRoom *)MyRoom_Get();
    if (myRoom)
        MyRoom_FreeTexBank(myRoom);
    Field_ReleaseMapResources();
    Field_ReleaseSubMapPak();
    Field_RequestSubMapPak(BgField_GetId(), -1, fieldId);
    Event_RefreshCurrentPaks(fieldId);
}

FORCE_INLINE void FinishSubMapChange(Script *script, Pos3W &servantPosition, Pos3W &servantRotation)
{
    Field_LoadMapTextures(BgField_GetId());
    int servantId = g_Save.servantId;
    Addr paramIndex = CharaParam_FindIndex(servantId);
    int kind = ACTOR_KIND_SERVANT;
    int none = -1;
    int costume = g_Save.servantCostume;
    CharaPack_Spawn(
        0, kind, servantId, 1, -1, paramIndex, 1, g_Save.servantParam, 1, 1, costume, 1, none, 0, 0, 0, 0, 0, 0);
    CharaPack_SetPosition(kind, &servantPosition);
    CharaPack_SetRotation(kind, &servantRotation);
    MyRoom *myRoom = (MyRoom *)MyRoom_Get();
    if (myRoom)
        MyRoom_LoadAssets(myRoom);
    script->pc += 1;
}

FORCE_INLINE void SwapCostumePart2(Script *script, int *pc, int *&enabled)
{
    script->pc = Script_ReadOpOperand(script, pc, &enabled);
    if (*enabled) {
        Actor *player = Actor_FindById(g_Save.playerId);
        if (!player)
            return;
        if (player->id != CHARA_WOMAN)
            return;
        g_SavedCostumePart2 = player->costumeTextures.part2;
        int part0 = Actor_GetCostumePart0(player);
        Player_SetCostume(part0, Actor_GetFemaleCostumePart1(player), 5);
    } else {
        Actor *player = Actor_FindById(g_Save.playerId);
        if (!player)
            return;
        if (player->id != CHARA_WOMAN)
            return;
        if (Actor_GetCostumePart2(player) != 5)
            return;
        int part0 = Actor_GetCostumePart0(player);
        Player_SetCostume(part0, Actor_GetFemaleCostumePart1(player), g_SavedCostumePart2);
    }
}

FORCE_INLINE void HideChosenServant(Script *script)
{
    g_Save.chosenServantId = g_Save.servantId;
    g_Save.chosenServantCostume = g_Save.servantCostume;
    g_Save.servantId = CHARA_ELIZABETH_PARTNER;
    g_Save.servantCostume = -1;
    script->pc += 1;
}

FORCE_INLINE void RestoreChosenServant(Script *script)
{
    g_Save.servantId = g_Save.chosenServantId;
    g_Save.servantCostume = g_Save.chosenServantCostume;
    ServantParam_Copy((ServantParam *)g_Save.servantParam, CharaParam_FindIndex(g_Save.servantId), g_Save.servantLevel);
    script->pc += 1;
}

FORCE_INLINE void SetPosition(Script *script, int *pc)
{
    float x = ((float *)pc)[1];
    float y = ((float *)pc)[2];
    float z = ((float *)pc)[3];
    Actor *actor = Actor_FindByName((const char *)(pc + 4));
    if (actor) {
        Pos3W position;
        Vec3_Set((Vec3 *)&position, x, y, z);
        Actor_SetPosVec(actor, &position);
    }
    script->pc += 4;
    SkipName(script);
}

FORCE_INLINE void RespawnEnemy(Script *script, int *pc)
{
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    if (actor && (actor->flags & ACTOR_WAITING_RESPAWN) && actor->respawnEvent != -1) {
        actor->respawnTime = 0;
        Pos3W soundPosition;
        Sound_PlaySeAt(0x3F, (Addr)Vec3_CopyIfSet(&soundPosition, &actor->spawnPos.x), 5.0f, 24.0f, 1.0f, 0.0f);
        Actor_SetPosVec(actor, &actor->spawnPos.x);
        Actor_SetAiState(actor, 0);
        ActorMgr_Link(actor);
        actor->flags &= ~(ACTOR_WAITING_RESPAWN | ACTOR_DEFEATED);
        Actor_StartOverlay(actor, 10, 3, 0, -1);
        Actor_SetAction(actor, ACTION_IDLE, 0);
        Chara_SetHp(actor, Chara_GetMaxHp(actor));
        Chara_SetMp(actor, Chara_GetMaxMp(actor));
        actor->fadeStep = ACTOR_FADE_STEPS;
        actor->safeTime = 0;
        actor->flags |= ACTOR_DISTANCE_FADING;
        actor->motionSet->flags &= ~MOTION_SET_FADE;
    }
    script->pc += 1;
    SkipName(script);
}

FORCE_INLINE void SetScriptEntry(Script *script, int *pc)
{
    int entry = pc[1];
    Actor *actor = Actor_FindByName((const char *)(pc + 2));
    if (actor)
        Actor_SetScriptEntry(actor, entry);
    script->pc += 2;
    SkipName(script);
}

FORCE_INLINE void SetAssetFlag1(Script *script, int *pc)
{
    Actor *actor = Actor_FindByName((const char *)(pc + 1));
    if (actor)
        actor->assetFlags |= 1;
    script->pc += 1;
    SkipName(script);
}

FORCE_INLINE void SetDrawDistance(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    float distance = ((float *)script->pc)[1];
    script->pc += 2;
    if (actor)
        Actor_SetDrawDistance(actor, distance);
}

FORCE_INLINE void PlayMotionOnce(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *source = Actor_FindByName((const char *)name);
    Actor *actor = source;
    SkipGivenName(script, name);
    int *args = script->pc;
    int motion = args[1];
    int mode = args[2];
    float frame = ((float *)args)[3] * 2.0f;
    script->pc = args + 4;
    if (!actor)
        return;
    actor->motionSet->flags &= ~MOTION_SET_LOOP;
    actor->flags |= ACTOR_PLAYING_FIXED_MOTION;
    actor->motionSet->flags |= MOTION_SET_FADE;
    Actor_PlayMotionOf(actor, source, motion, mode, frame);
    actor->footprintDelay = 4;
}

FORCE_INLINE void PlayMotionOnceNoFade(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *source = Actor_FindByName((const char *)name);
    Actor *actor = source;
    int *start = script->pc;
    int size = strlen((const char *)name) + 1;
    int *args = start + STRING_WORDS(size);
    script->pc = args;
    int motion = args[1];
    int mode = args[2];
    float frame = ((float *)args)[3] * 2.0f;
    script->pc = args + 4;
    if (!actor)
        return;
    actor->motionSet->flags &= ~MOTION_SET_LOOP;
    actor->flags |= ACTOR_PLAYING_FIXED_MOTION;
    actor->motionSet->flags &= ~MOTION_SET_FADE;
    Actor_PlayMotionOf(actor, source, motion, mode, frame);
    actor->motionSet->flags |= MOTION_SET_FADE;
    actor->footprintDelay = 4;
}

FORCE_INLINE void TurnToFieldObj(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    int *start = script->pc;
    int size = strlen((const char *)name) + 1;
    int *rest = start + STRING_WORDS(size);
    int *objName = rest + 1;
    script->pc = rest;
    int objSize = strlen((const char *)objName) + 1;
    script->pc = rest + STRING_WORDS(objSize);
    int number = script->pc[1];
    float turnSpeed = ((float *)script->pc)[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((const char *)objName, number);
    if (actor && fieldObj)
        Actor_TurnTowardPosition(actor, &fieldObj->position, turnSpeed);
}

FORCE_INLINE void SetHalfSpeed(Script *script, int *pc)
{
    int kind = pc[1];
    int mode = pc[2];
    Actor *actor = Actor_FindByKind(kind);
    if (actor) {
        float scale = 1.0f;
        if (mode > 0 && mode < 2)
            scale = 0.5f;
        actor->baseSpeedScale = scale;
    }
    script->pc += 3;
}

FORCE_INLINE void SetRoll(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    float roll = ((float *)script->pc)[1] * 0.017453292f;
    script->pc += 2;
    if (actor) {
        Pos3W rotation;
        Vec3_CopyIfSet(&rotation, Actor_GetRotation(actor));
        rotation.z = roll;
        Actor_SetRotation(actor, &rotation);
        Actor_SyncLookAt(actor);
    }
}

FORCE_INLINE void SetImmovable(Script *script, int *pc)
{
    int immovable = pc[1];
    int *name = pc + 2;
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor) {
        if (immovable) {
            actor->flags |= ACTOR_IMMOVABLE;
        } else
            actor->flags &= ~ACTOR_IMMOVABLE;
    }
    int *p = script->pc + 2;
    script->pc = p;
    int size = strlen((const char *)name) + 1;
    script->pc = p + STRING_WORDS(size);
}

FORCE_INLINE void ReleasePackByKind(Script *script, int *pc, Actor *noActor)
{
    int kind = pc[1];
    if (Actor_FindByKind(kind)) {
        Chara_ReleaseResources(noActor, 1);
        FreeCharaData(noActor->id);
        CharaPack_ReleaseByKind(kind);
    }
    script->pc += 2;
}

FORCE_INLINE void UnloadTitleMaster(Script *script)
{
    Actor *actor = Actor_FindByName("tmaster");
    if (actor) {
        int id = actor->id;
        CharaPack_SaveTransformById(actor->kind);
        Chara_ReleaseResources(actor, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    script->pc += 1;
}

FORCE_INLINE void UnloadTitleServant(Script *script)
{
    Actor *actor = Actor_FindByName("tservant");
    if (actor) {
        int id = actor->id;
        CharaPack_SaveTransformById(actor->kind);
        Chara_ReleaseResources(actor, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    script->pc += 1;
}

FORCE_INLINE void SetLookAtAngles(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    int *args = script->pc;
    float x = ((float *)args)[1];
    float y = ((float *)args)[2];
    float z = ((float *)args)[3];
    int time = args[4];
    int mode = args[5];
    script->pc = args + 6;
    if (actor)
        Actor_SetLookAtAngles(actor, time, mode, x, y, z);
}

FORCE_INLINE void KeepActive(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    int enable = script->pc[1];
    if (actor) {
        if (!enable) {
            actor->flags &= ~ACTOR_ALWAYS_ACTIVE;
            actor->flags &= ~ACTOR_NO_DISTANCE_FADE;
        } else {
            actor->flags |= ACTOR_ALWAYS_ACTIVE;
            actor->flags |= ACTOR_NO_DISTANCE_FADE;
        }
    }
    script->pc += 2;
}

FORCE_INLINE void ReloadScriptPlayer(Script *script)
{
    if (g_ScriptPlayerId != -1)
        CharaPack_ReloadByName(Chara_GetName(g_ScriptPlayerId));
    script->pc += 1;
}

FORCE_INLINE void ReloadScriptServant(Script *script)
{
    if (g_ScriptServantId != -1)
        CharaPack_ReloadByName(Chara_GetName(g_ScriptServantId));
    script->pc += 1;
}

FORCE_INLINE void UnloadActor(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor) {
        int id = actor->id;
        Chara_ReleaseResources(actor, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    SkipGivenName(script, name);
    script->pc += 1;
}

FORCE_INLINE void ReloadActorPack(Script *script, int *pc)
{
    int *name = pc + 1;
    CharaPack_ReloadByName(name);
    SkipGivenName(script, name);
    script->pc += 1;
}

FORCE_INLINE void ShowShape(Script *script, int *pc)
{
    int show = pc[1];
    int *args = pc + 1;
    int *shapeName = args + 1;
    script->pc = args;
    int size = strlen((const char *)shapeName) + 1;
    args += STRING_WORDS(size);
    script->pc = args;
    int *name = script->pc + 1;
    script->pc = name;
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor)
        Actor_ShowShape(actor, (const char *)shapeName, show);
    SkipGivenName(script, name);
}

FORCE_INLINE void DrainMp(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    int amount = script->pc[1];
    if (amount > 100)
        amount = 100;
    if (amount < -1)
        amount = 0;
    if (actor && amount > 0) {
        int mp = Chara_GetMp(actor);
        amount = (int)((float)Chara_GetMaxMp(actor) / 100.0f * (float)amount);
        if (amount < 1)
            amount = 1;
        mp -= amount;
        if (mp < 1)
            mp = 1;
        Chara_SetMp(actor, mp);
    }
    script->pc += 2;
}

FORCE_INLINE void RestartIdleMotions(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            if (actor) {
                actor->flags |= ACTOR_PLAYING_FIXED_MOTION;
                actor->motionSet->flags |= MOTION_SET_LOOP;
                actor->motionSet->flags &= ~MOTION_SET_FADE;
                Actor_PlayMotionOf(actor, actor, -1, actor->motionMode, 0.0f);
                actor->motionSet->flags |= MOTION_SET_FADE;
                actor->footprintDelay = 4;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void JumpIfVisible(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    if (actor) {
        if (!(actor->flags & ACTOR_UNLINKED))
            script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
        else
            script->pc += 2;
    } else {
        script->pc += 2;
    }
}

FORCE_INLINE void JumpIfHidden(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    SkipGivenName(script, name);
    if (actor) {
        if ((actor->flags & ACTOR_UNLINKED) != 0)
            script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
        else
            script->pc += 2;
    } else {
        script->pc += 2;
    }
}

FORCE_INLINE void IsPlayerPressingButton(Script *script)
{
    int pressing = 0;
    Actor *actor = Actor_FindById(g_Save.playerId);
    if (actor && actor->action == ACTION_PLAYER_BUTTON)
        pressing = 1;
    SetResult(script, pressing);
    script->pc += 1;
}

FORCE_INLINE void SilenceEnemySteps(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            if (actor && CharaId_IsEnemy(actor->id))
                actor->stateFlags |= ACTOR_STATE_SILENT_STEPS;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void RestoreEnemySteps(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *actor = node->actor;
            if (actor && CharaId_IsEnemy(actor->id))
                actor->stateFlags &= ~ACTOR_STATE_SILENT_STEPS;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SelectAnkle(Script *script, int *pc, int *&ankle)
{
    script->pc = Script_ReadOpOperand(script, pc, &ankle);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_SelectAnkle(actor, *ankle);
    SkipName(script);
}

FORCE_INLINE void ShowCheek(Script *script, int *pc, int *&show)
{
    script->pc = Script_ReadOpOperand(script, pc, &show);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    if (actor)
        Actor_ShowCheek(actor, *show);
    SkipName(script);
}

FORCE_INLINE void SetNoFootprints(Script *script, int *pc)
{
    int *name = pc + 1;
    int size = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(size);
    int noFootprints = script->pc[1];
    Actor *actor = Actor_FindByName((const char *)name);
    if (actor) {
        if (noFootprints)
            actor->assetFlags |= ACTOR_ASSET_NO_FOOTPRINTS;
        else
            actor->assetFlags &= ~ACTOR_ASSET_NO_FOOTPRINTS;
    }
    script->pc += 2;
}

FORCE_INLINE void PlaceSpawnedPlayer(Actor *player, int *&side, int *&entryPoint)
{
    int markerId = g_GameState.entryPoint;
    DesignData *design = (DesignData *)BgField_GetDesign();
    player->flags |= ACTOR_ALWAYS_ACTIVE | ACTOR_IS_MASTER;
    if (*side == 1)
        player->flags |= ACTOR_USES_AI;
    if (*side == 0 && (g_GameState.flags & GAME_RESUME_POSITION)) {
        Pos3W resume;
        resume.x = g_Save.resumeX;
        resume.y = g_Save.resumeY;
        resume.z = g_Save.resumeZ;
        Actor_SetPosVec(player, &resume);
        Actor_SetRotY(player, g_Save.resumeYaw);
        g_GameState.flags = g_GameState.flags & ~GAME_RESUME_POSITION;
    } else if (design) {
        if (*entryPoint != -1) {
            int wanted = *entryPoint;
            markerId = wanted;
        }
        DesignMarker *marker = DesignData_FindStartMarker(design, markerId);
        if (marker) {
            Actor_SetPosVec(player, &marker->position);
            Actor_SetRotY(player, marker->rotation.y);
        } else {
            Pos3W origin;
            Vec3_Set((Vec3 *)&origin, 0.0f, 0.0f, 0.0f);
            Actor_SetPosVec(player, &origin);
            Actor_SetRotY(player, 0.0f);
        }
    }
    Actor_SyncLookAt(player);
    player->footprintDelay = 4;
    if ((g_GameState.flags & GAME_DUNGEON) && *side == 0) {
        Pos3W position;
        Actor_GetPos(player, &position);
        BgField_UpdateCurrentVisibility(&position);
    }
}

FORCE_INLINE void PlaceBehindPlayer(Actor *player, Actor *servant)
{
    float yaw = Actor_GetYaw(player);
    servant->leader = player;
    Pos3W position;
    player->partner = servant;
    Actor_GetPos(player, &position);
    position.x = position.x - sinf(yaw) * 1.5f;
    position.z = position.z - cosf(yaw) * 1.5f;
    Actor_SetPosVec(servant, &position);
    Actor_SetRotY(servant, yaw);
    Actor_SyncLookAt(servant);
    servant->flags |= ACTOR_IS_PARTNER;
    servant->footprintDelay = 4;
}

FORCE_INLINE void PlaceSpawnedServant(Actor *servant, Actor *player, int charaId)
{
    if (g_GameState.flags & GAME_DUNGEON) {
        if (player)
            PlaceBehindPlayer(player, servant);
        if (g_GameState.flags & GAME_DUNGEON)
            Chara_FillMp(servant, 1, 0);
        else
            Chara_FillMp(servant, 0, 0);
        servant->flags |= ACTOR_USES_AI | ACTOR_ALWAYS_ACTIVE;
    } else {
        const char *name = Chara_GetName(charaId);
        Chara_FillMp(servant, 0, 0);
        if (name)
            Actor_ShowByName(name, 0);
    }
}

int *ScriptOp_Chara(Script *script)
{
    Actor *cur = 0;
    static Pos3W s_servantPosition(0.0f, 0.0f, 0.0f);
    static Pos3W s_servantRotation(0.0f, 0.0f, 0.0f);
    int *a;
    int *b;
    int *c;
    int *d;
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        Actor *act = Actor_FindByNameOrId((const char *)(pc + 1));
        SetResult(script, (Addr)act);
        SkipOpAndName(script);
        break;
    }
    case 1: {
        Actor *act = Actor_FindTargetableByName((const char *)(pc + 1));
        SetResult(script, (Addr)act);
        SkipOpAndName(script);
        break;
    }
    case 2:
        FindActorByKind(script, pc, a);
        break;
    case 3:
        SetFoundActorFlags(script, pc, a, b);
        break;
    case 4:
        SetFoundActorPosition(script, pc, a);
        break;
    case 8:
        SetFoundActorYaw(script, pc, a);
        break;
    case 9:
        SpawnNpcModel(script, pc, a, b, c);
        break;
    case 14: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        SetResult(script, (Addr)act);
        SkipOpAndName(script);
        break;
    }
    case 15:
        TurnToActor(script, pc);
        break;
    case 16: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act && !Actor_IsMoveDone(act))
            return 0;
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += STRING_WORDS(n) + 1;
        script->pc = pc;
        break;
    }
    case 17: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        int outfit = -1;
        int costume = -1;
        void *playerParam = 0;
        void *servantParam = 0;
        int playerId, servantId;
        if (*a == 0) {
            playerId = g_Save.playerId;
            servantId = g_Save.servantId;
            playerParam = &g_Save.masterId;
            servantParam = &g_Save.servantParam;
            outfit = g_Save.playerOutfit;
            costume = g_Save.servantCostume;
        } else {
            playerId = *c;
            servantId = *d;
        }
        Addr playerIndex = CharaParam_FindIndex(playerId);
        Addr servantIndex = CharaParam_FindIndex(servantId);
        if (playerId != -1) {
            cur = Chara_LoadModel(
                *a, *a * 2, playerId, -1, playerIndex, 1, (Addr)playerParam, 1, 1, outfit, 1, 0, 0, 0, 0);
            if (cur)
                PlaceSpawnedPlayer(cur, a, b);
        }
        if (servantId == -1)
            break;
        Actor *servant = Chara_LoadModel(
            *a, *a * 2 + 1, servantId, -1, servantIndex, 1, (Addr)servantParam, 1, 1, costume, 1, 0, 0, 0, 0);
        if (servant)
            PlaceSpawnedServant(servant, cur, servantId);
        break;
    }
    case 18:
        MoveToPositionNameLast(script, pc);
        break;
    case 19:
        MoveToMarker(script, pc, a);
        break;
    case 20:
        PlaceAtMarker(script, pc, a);
        break;
    case 21:
        TurnToMarkerYaw(script, pc, a);
        break;
    case 22:
        ScriptOp_PlayMotionOf(script, 0, 1, 0);
        break;
    case 23:
        ScriptOp_PlayMotionOf(script, 1, 1, 0);
        break;
    case 24: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act) {
            if (!(act->motionSet->flags & MOTION_SET_DONE))
                return 0;
            SkipOpAndName(script);
        } else {
            SkipOpAndName(script);
        }
        break;
    }
    case 25:
        SetAction(script, pc, a);
        break;
    case 26:
        HideActor(script, pc);
        break;
    case 27:
        ShowActor(script, pc);
        break;
    case 28:
        SetHands(script, pc, a, b);
        break;
    case 29:
        SetHome(script, pc, a);
        break;
    case 30: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        SkipName(script);
        break;
    }
    case 31:
        StartFade(script, pc, a, b, c);
        break;
    case 32:
        GetDistanceToArea(script, pc, a, b);
        break;
    case 33:
        SetIdleMotion(script, pc, a);
        break;
    case 34:
        SetStateFlags(script, pc, a);
        break;
    case 35:
        ClearStateFlags(script, pc, a);
        break;
    case 36:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        CharaPack_SetAliasById(*a, script->pc);
        SkipName(script);
        break;
    case 37:
        SetFlags(script, pc, a);
        break;
    case 38:
        ClearFlags(script, pc, a);
        break;
    case 39:
        ClearOptions(script, pc, a);
        break;
    case 40:
        script->pc = pc + 1;
        Actor_FindByName((const char *)script->pc);
        SkipName(script);
        script->pc += 1;
        break;
    case 41:
        SetLookAtMode(script);
        break;
    case 42:
        SetLookAtRange(script, pc);
        break;
    case 43:
        LookAtMarker(script);
        break;
    case 44:
        SetArriveDistance(script, pc, a);
        break;
    case 45:
        script->pc = pc + 1;
        Actor_FindByName((const char *)script->pc);
        SkipName(script);
        break;
    case 46:
        script->pc = 1 + pc;
        Actor_FindByName((const char *)script->pc);
        SkipName(script);
        break;
    case 47:
        SelectFace(script, pc, a);
        break;
    case 48:
        AttachArea(script, pc, a);
        break;
    case 49:
        ShowWeapon(script, pc, a, b);
        break;
    case 50:
        ResumeAllActors(script);
        break;
    case 51:
        SaveReturnPlaces(script);
        break;
    case 52:
        TurnAllToReturnYaw(script, pc);
        break;
    case 53:
        StartLookAtMode(script, pc);
        break;
    case 54:
        LookAtActor(script);
        break;
    case 55:
        TurnToActorOutOfView(script, pc);
        break;
    case 56:
        StartLookAtActor(script);
        break;
    case 57:
        EnableLookPitch(script, pc);
        break;
    case 58:
        DisableLookPitch(script, pc);
        break;
    case 60:
        EnableLookYaw(script, pc);
        break;
    case 61:
        DisableLookYaw(script, pc);
        break;
    case 62:
        ClearLookAtHold(script);
        break;
    case 63:
        SetLookAtHold(script, pc);
        break;
    case 64:
        EnableLookBody(script, pc);
        break;
    case 65:
        DisableLookBody(script, pc);
        break;
    case 66:
        DisableLookAt(script, pc);
        break;
    case 67:
        EnableLookAt(script, pc);
        break;
    case 68:
        ScriptOp_PlayMotionOf(script, 0, 0, 0);
        break;
    case 69:
        ScriptOp_PlayMotionOf(script, 1, 0, 0);
        break;
    case 70:
        SetAiGoal(script, pc, a);
        break;
    case 71:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor_FindByName((const char *)script->pc);
        SkipName(script);
        break;
    case 72:
        SetBlinkMode(script, pc, a);
        break;
    case 73:
        SetRespawnEvent(script, pc, a, b);
        break;
    case 74:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_SetNoCollideOthers(Actor_FindByName((const char *)script->pc), *a, *b);
        SkipName(script);
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_RequestHidden(Actor_FindByName((const char *)script->pc), *a, *b);
        SkipName(script);
        break;
    case 76:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_SetFlags(*a, 4, *b);
        break;
    case 77:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_ClearFlags(*a, 4, *b);
        break;
    case 78:
        SetAiEvents(script, pc, a);
        break;
    case 79:
        ClearAiEvents(script, pc, a);
        break;
    case 80:
        script->pc = pc + 1;
        break;
    case 81:
        SetContextActor(script, pc);
        break;
    case 82:
        TurnToCurrentTrigger(script, pc);
        break;
    case 83:
        SetParamLevel(script, pc, a);
        break;
    case 84:
        SuspendAllLookAt(script);
        break;
    case 85:
        ClearFollow(script, pc);
        break;
    case 86: {
        if (!Actor_IsFollowDone(Actor_FindByName((const char *)(pc + 1))))
            return 0;
        SkipOpAndName(script);
        break;
    }
    case 87:
        FollowPath(script, pc);
        break;
    case 88:
        PlaceAtPosition(script, pc);
        break;
    case 89:
        MoveToPosition(script, pc);
        break;
    case 90:
        TurnToYaw(script, pc);
        break;
    case 91:
        MoveByOffset(script, pc);
        break;
    case 92:
        TurnByAngle(script, pc);
        break;
    case 93:
        TurnToMarker(script, pc, a);
        break;
    case 94:
        SendAiEvent(script, pc, a);
        break;
    case 95:
        SetPatrolPoint(script, pc, a);
        break;
    case 96:
        ActorMgr_ClearInvisible();
        script->pc += 1;
        break;
    case 97:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        ActorMgr_DisableLookAt(*a);
        break;
    case 98:
        ScriptOp_PlayMotionOf(script, 0, 1, 1);
        break;
    case 99:
        ScriptOp_PlayMotionOf(script, 1, 1, 1);
        break;
    case 100:
        ScriptOp_PlayMotionOf(script, 0, 0, 1);
        break;
    case 101:
        ScriptOp_PlayMotionOf(script, 1, 0, 1);
        break;
    case 102:
        Actor_ResetPlayerTriggerZone();
        script->pc += 1;
        break;
    case 103:
        MakePartners(script, pc);
        break;
    case 104:
        PlaceAtReturn(script, pc);
        break;
    case 105:
        SetHair(script, pc, a, b);
        break;
    case 106: {
        int n = strlen(script->str + 4) + 1;
        pc += STRING_WORDS(n) + 1;
        script->pc = pc;
        break;
    }
    case 107:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        ActorMgr_SetNoCollideEnemies(*a);
        break;
    case 108:
        IsPartyDown(script);
        break;
    case 109:
        StartFadeFrom(script, pc, a, b, c, d);
        break;
    case 110:
        RespawnServant(script);
        break;
    case 111:
        StartTint(script, pc, a, b, c, d);
        break;
    case 112:
        SpawnNpcPack(script, pc);
        break;
    case 113:
        SpawnPartyPacks(script, pc);
        break;
    case 114:
        SetScale(script, pc);
        break;
    case 115:
        PlayMotionRange(script, pc);
        break;
    case 116:
        if (!CharaRes_AllReady())
            return 0;
        script->pc += 1;
        break;
    case 117:
        SetNoCollide(script, pc);
        break;
    case 118:
        SetEyeTexture(script, pc);
        break;
    case 119:
        SetMouthTexture(script, pc);
        break;
    case 120:
        StartOverlay(script, pc);
        break;
    case 121: {
        Actor_FindByName((const char *)(pc + 1));
        SkipName(script);
        break;
    }
    case 122:
        ChangeOutfit(script, pc);
        break;
    case 123:
        TurnToPosition(script, pc);
        break;
    case 124:
        LookAtPosition(script, pc, cur);
        break;
    case 125:
        LookAtActorPosition(script, pc, cur);
        break;
    case 126:
        PlacePartyAtMarker(script, pc);
        break;
    case 127:
        PlaceNearActor(script, pc);
        break;
    case 128:
        CharaPack_SetBattleEnemyId(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 129:
        SetDeathTextures(script, pc);
        break;
    case 130:
        CharaPack_SetScriptMarker(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 131:
        SpawnNpcPackOnce(script, pc);
        break;
    case 132:
        ReleaseUnusedActor(script, pc);
        break;
    case 133:
        ReplaceActor(script, pc);
        break;
    case 134:
        PlaceServantNearPlayer(script);
        break;
    case 135:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Player_SetCostume(*a, *b, *c);
        break;
    case 136:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Player_SetColors(*a, *b);
        break;
    case 137:
        RequestSubMap(script, pc, a, s_servantPosition, s_servantRotation);
        break;
    case 138:
        if (!Field_IsSubMapPakReady())
            return 0;
        if (!Event_IsCurrentNotLoading())
            return 0;
        script->pc += 1;
        break;
    case 139:
        FinishSubMapChange(script, s_servantPosition, s_servantRotation);
        break;
    case 140:
        SwapCostumePart2(script, pc, a);
        break;
    case 142:
        ActorMgr_MakeGray();
        script->pc += 2;
        break;
    case 143:
        ActorMgr_MakeSepia();
        script->pc += 2;
        break;
    case 144:
        HideChosenServant(script);
        break;
    case 145:
        RestoreChosenServant(script);
        break;
    case 146:
        SetPosition(script, pc);
        break;
    case 147:
        RespawnEnemy(script, pc);
        break;
    case 148:
        SetScriptEntry(script, pc);
        break;
    case 149:
        SetAssetFlag1(script, pc);
        break;
    case 150:
        CharaPack_RequestNew(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 151:
        SetDrawDistance(script, pc);
        break;
    case 152:
        PlayMotionOnce(script, pc);
        break;
    case 153:
        PlayMotionOnceNoFade(script, pc);
        break;
    case 154:
        TurnToFieldObj(script, pc);
        break;
    case 155:
        SetHalfSpeed(script, pc);
        break;
    case 156:
        SetRoll(script, pc);
        break;
    case 157:
        SetImmovable(script, pc);
        break;
    case 158:
        ReleasePackByKind(script, pc, cur);
        break;
    case 159:
        UnloadTitleMaster(script);
        break;
    case 160:
        UnloadTitleServant(script);
        break;
    case 161:
        SetLookAtAngles(script, pc);
        break;
    case 162: {
        int value = pc[1];
        script->pc = pc + 2;
        g_ScriptContext.spawnVariant = value;
    } break;
    case 163:
        KeepActive(script, pc);
        break;
    case 164:
        ReloadScriptPlayer(script);
        break;
    case 165:
        ReloadScriptServant(script);
        break;
    case 166:
        UnloadActor(script, pc);
        break;
    case 167:
        ReloadActorPack(script, pc);
        break;
    case 168: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        if (actor) {
            if (!Actor_IsLookAtDone(actor))
                return 0;
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + STRING_WORDS(n);
            script->pc++;
        } else {
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + STRING_WORDS(n);
            script->pc++;
        }
        break;
    }
    case 169:
        ShowShape(script, pc);
        break;
    case 170:
        DrainMp(script, pc);
        break;
    case 171:
        ActorMgr_ResetLookAt();
        script->pc += 1;
        break;
    case 172:
        ActorMgr_ResetLookAt();
        script->pc += 1;
        break;
    case 173:
        ActorMgr_SyncLookAt();
        script->pc += 1;
        break;
    case 174:
        RestartIdleMotions(script);
        break;
    case 175:
        JumpIfVisible(script, pc);
        break;
    case 176:
        JumpIfHidden(script, pc);
        break;
    case 177: {
        Actor *actor = Actor_FindById(g_Save.playerId);
        if (actor && actor->action == ACTION_PLAYER_BUTTON)
            return 0;
        script->pc += 1;
        break;
    }
    case 178:
        IsPlayerPressingButton(script);
        break;
    case 179:
        SilenceEnemySteps(script);
        break;
    case 180:
        RestoreEnemySteps(script);
        break;
    case 181:
        SelectAnkle(script, pc, a);
        break;
    case 182:
        ShowCheek(script, pc, a);
        break;
    case 183:
        SetNoFootprints(script, pc);
        break;
    case 184:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Player_SetAccessoryFlags(*a, *b);
        break;
    }
    return script->pc;
}
