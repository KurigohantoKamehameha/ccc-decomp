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
#include "game/chara_param_funcs.h"
#include "game/script_context_globals.h"
#include "game/save.h"
#include "game/game_state_funcs.h"
#include "game/design_parts.h"
#include "game/effect.h"
#include "game/field_obj.h"
#include "game/story_vars.h"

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
void CharaPack_RequestNew(int, int);

void CharaPack_SaveTransformById(int);
void CharaPack_UnloadByCharaId(int);
void CharaPack_ReloadByName(const void *);

void CharaPack_Spawn(int, int, int, int, int, int, int, void *, int, int, int, int, int, int, int, int, int, int, int);
}

FORCE_INLINE void SkipName(Script *script)
{
    int *text = script->pc;
    int size = strlen(script->str) + 1;
    script->pc = text + STRING_WORDS(size);
}

FORCE_INLINE Actor *ReadActor(Script *script)
{
    Actor *act = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    return act;
}

FORCE_INLINE void SetResult(Script *script, int value)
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
FORCE_INLINE void FindActorByKind(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    int kind = *a;
    Actor *act = Actor_FindByKind(kind);
    SetResult(script, (int)act);
}

FORCE_INLINE void SetFoundActorFlags(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    Actor *act = (Actor *)*a;
    if (act)
        act->flags |= *b;
}

FORCE_INLINE void SetFoundActorPosition(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = (Actor *)*a;
    if (act != 0) {
        const Pos3W *v_src = (Pos3W *)script->pc;
        Pos3W v;
        Pos3W *pk_v = &v;
        v.x = v_src->x;
        v.y = v_src->y;
        v.z = v_src->z;
        Actor_SetPosVec(act, &v);
        act->footprintDelay = 4;
    }
    script->pc += 3;
}

FORCE_INLINE void SetFoundActorYaw(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = (Actor *)*a;
    Pos3W r;
    r.x = 0.0f;
    r.y = *(float *)script->pc * 0.017453292f;
    r.z = 0.0f;
    if (act != 0) {
        Actor_SetRotationVec(act, &r);
        Actor_SyncLookAt(act);
    }
    script->pc += 1;
}

FORCE_INLINE void SpawnNpcModel(Script *script, int *pc, int *&a, int *&b, int *&c)
{
    int shouldSpawn;
    shouldSpawn = 1;
    int option = 0;
    int charaId;
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    charaId = Chara_FindIdByName((const char *)script->pc);
    if (CharaId_IsServant(charaId) && g_Save.servantId != charaId) {
        shouldSpawn = 0;
    }
    if (0 != shouldSpawn) {
        option = *c;
        if (option == -1) {
            option = 1;
        }
        Actor *act;
        act = Chara_LoadModel(
            1, *a, charaId, *b, CharaParam_FindIndex(charaId), 1, (int)((void *)0), option, 0, -1, 1, 0, 0, 0, 0);
        if (act != 0) {
            act->flags = 0x800141 | act->flags;
            if (0x40 & g_GameState.flags) {
                act->flags = act->flags & ~0x100;
                if (CharaId_IsNpc(act->id)) {
                    act->flags = act->flags | 0x10000000;
                }
            }
        }
    }
    SkipName(script);
}

FORCE_INLINE void TurnToActor(Script *script, int *pc)
{
    Pos3W pos;
    float *turnSpeed;
    Actor *to;
    to = 0;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    Actor *from;
    from = ReadActor(script);
    to = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    SetResult(script, 0);
    if (to && from) {
        Actor_GetPos(to, &pos);
        int r;
        r = Actor_TurnTowardPosition(from, &pos, *turnSpeed);
        SetResult(script, r);
    }
}

FORCE_INLINE void MoveToPositionNameLast(Script *script, int *pc)
{
    Pos3W v;
    float *t;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
    const Pos3W *v_src = (Pos3W *)script->pc;
    v.x = v_src->x;
    v.y = v_src->y;
    v.z = v_src->z;
    script->pc += 3;
    Actor *act = ReadActor(script);
    if (act)
        Actor_MoveTo(act, &v, *t);
}

FORCE_INLINE void MoveToMarker(Script *script, int *pc, int *&a)
{
    float *t;
    script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
    Actor *act = ReadActor(script);
    if (!act)
        return;
    void *spawn = (void *)BgField_GetDesign();
    if (!spawn)
        return;
    DesignMarker *marker = DesignData_FindStartMarker((DesignData *)spawn, *a);
    if (marker == 0)
        return;
    Actor_MoveTo(act, (Pos3W *)&marker->position, *t);
}

FORCE_INLINE void PlaceAtMarker(Script *script, int *pc, int *&a)
{
    Actor *act;
    int mask = 0;
    script->pc = Script_ReadOpOperand(script, pc, &a);
    act = Actor_FindByName((const char *)script->pc);
    int *base = script->pc;
    int count = strlen((const char *)base) + 1;
    count += 3;
    mask = ~3;
    script->pc = base + (count & mask) / 4;
    if (!act) {
        return;
    }
    void *spawn;
    spawn = (void *)BgField_GetDesign();
    if (!spawn) {
        return;
    }
    int startMarkerId;
    startMarkerId = 0;
    int markerId;
    markerId = *a;
    startMarkerId = markerId;
    DesignMarker *marker;
    marker = DesignData_FindStartMarker((DesignData *)spawn, startMarkerId);
    if (!marker) {
        return;
    }
    Actor_SetPosVec(act, (Pos3W *)&marker->position);
    Actor_SetRotY(act, marker->rotation.y);
    Actor_UpdateGround(act);
    Actor_SyncLookAt(act);
    act->moveFlags &= mask;
    act->footprintDelay = 4;
    act->moving = 0;
}

FORCE_INLINE void TurnToMarkerYaw(Script *script, int *pc, int *&a)
{
    float *t;
    script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
    Actor *act = ReadActor(script);
    SetResult(script, 0);
    if (!act)
        return;
    void *spawn = (void *)BgField_GetDesign();
    if (spawn == 0)
        return;
    DesignMarker *marker = DesignData_FindStartMarker((DesignData *)spawn, *a);
    if (!marker)
        return;
    int r = Actor_TurnToRad(act, marker->rotation.y, *t);
    SetResult(script, r);
}

FORCE_INLINE void SetAction(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        Actor_SetAction(act, *a, 1);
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

FORCE_INLINE void SetHands(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act != 0)
        Actor_SetHands(act, *a, *b, 0);
    SkipName(script);
}

FORCE_INLINE void SetHome(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByKind(*a);
    if (act) {
        act->spawnPos.x = ((float *)script->pc)[0];
        act->spawnPos.y = ((float *)script->pc)[1];
        act->spawnPos.z = ((float *)script->pc)[2];
        act->homeRange = ((float *)script->pc)[3];
    }
    script->pc += 4;
}

FORCE_INLINE void StartFade(Script *script, int *pc, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act) {
        Actor_StartFade(act, *a, *b, *c);
    }
    SkipName(script);
}

FORCE_INLINE void GetDistanceToArea(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (BgField_GetNavigation() && act) {
        AreaShape *area = AreaShape_FindByGroup(*a);
        if (area) {
            Pos3W pos;
            Pos3W *pk_pos = &pos;
            Actor_GetPos(act, &pos);
            int d =
                NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &pos, (const void *)(*(int *)&area->shape)) -
                *b;
            SetResult(script, d);
        } else {
            SetResult(script, 99999);
        }
    }
    SkipName(script);
}

FORCE_INLINE void SetIdleMotion(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act) {
        act->motionMode = *a;
        act->primaryAction = ACTION_IDLE;
        act->flags |= 2;
    }
    SkipName(script);
}

FORCE_INLINE void SetStateFlags(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act != 0) {
        act->stateFlags |= *a;
    }
    SkipName(script);
}

FORCE_INLINE void ClearStateFlags(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        act->stateFlags &= ~*a;
    SkipName(script);
}

FORCE_INLINE void SetFlags(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act != 0)
        act->flags |= *a;
    SkipName(script);
}

FORCE_INLINE void ClearFlags(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        act->flags &= ~*a;
    SkipName(script);
}

FORCE_INLINE void ClearOptions(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        act->options &= ~*a;
    SkipName(script);
}

FORCE_INLINE void SetLookAtMode(Script *script)
{
    script->pc += 1;
    Actor *act = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (act)
        Actor_SetLookAtMode(act, *script->pc);
    script->pc += 1;
}

FORCE_INLINE void SetLookAtRange(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (act)
        Actor_SetLookAtRange(act, *(float *)script->pc);
    script->pc += 1;
}

FORCE_INLINE void LookAtMarker(Script *script)
{
    int markerId = 0;
    Actor *act = 0;
    script->pc = 1 + script->pc;
    act = ReadActor(script);
    markerId = *script->pc;
    script->pc = 1 + script->pc;
    if (!act) {
        return;
    }
    void *spawn;
    spawn = (void *)BgField_GetDesign();
    if (spawn == 0) {
        return;
    }
    DesignMarker *marker;
    marker = DesignData_FindStartMarker((DesignData *)spawn, markerId);
    if (0 == marker) {
        return;
    }
    Actor_LookAtPoint(act, marker->position.x, marker->position.y, marker->position.z);
}

FORCE_INLINE void SetArriveDistance(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByKind(*a);
    if (act)
        act->arriveDistance = *(float *)script->pc;
    script->pc = script->pc + 1;
}

FORCE_INLINE void SelectFace(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = ReadActor(script);
    if (act)
        Actor_SelectFace(act, *a);
}

FORCE_INLINE void AttachArea(Script *script, int *pc, int *&a)
{
    Actor *act;
    act = 0;
    script->pc = Script_ReadOpOperand(script, pc, &a);
    act = ReadActor(script);
    if (act == 0) {
        return;
    }
    void *p;
    p = DesignData_FindMarkerByData((DesignData *)BgField_GetDesign(), *a);
    if (p == 0) {
        return;
    }
    AreaShape *area;
    area = AreaShape_FindByShape(p);
    if (area)
        area->owner = act;
    Actor_GetPos(act, (Pos3W *)p);
}

FORCE_INLINE void ShowWeapon(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    Actor *act = ReadActor(script);
    if (act)
        Actor_ShowWeapon(act, *a, *b);
}

FORCE_INLINE void ResumeAllActors(Script *script)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *node;
        ActorLink *list = &g_ActorMgr[i].node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *act = node->actor;
            if (act->flags & 0x80008) {
                act->flags &= ~0x80008;
                act->primaryAction = ACTION_IDLE;
                act->flags |= 2;
                act->motionSet->flags &= ~1;
                Actor_SetMotionBlend(act, 0.16f);
            }
            act->flags &= ~0x4000000;
            Actor_ResumeLookAt(act);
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
        node = 0;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *act = node->actor;
            Actor_GetPos(act, &(*(Pos3W *)&act->returnPos));
            act->returnPitch = 0.0f;
            act->returnYaw = Actor_GetYaw(act);
            act->returnRoll = 0.0f;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void TurnAllToReturnYaw(Script *script, int *pc)
{
    float *t;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
    int i;
    i = 0;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        node = 0;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *act;
            act = node->actor;
            if ((act->flags & 0x11) == 0x11) {
                if (Actor_TurnToRad(act, act->returnYaw, *t))
                    Actor_SetAction(act, ACTION_TURN_SCRIPTED, 0);
                else
                    Actor_SetAction(act, ACTION_IDLE, 0);
                Actor_SetMotionBlend(act, 0.16f);
                act->flags &= ~0x10;
            }
        }
    }
}

FORCE_INLINE void StartLookAtMode(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (act)
        Actor_StartLookAtMode(act, *script->pc);
    script->pc += 1;
}

FORCE_INLINE void LookAtActor(Script *script)
{
    Actor *who;
    who = 0;
    script->pc = 1 + script->pc;
    who = 0;
    Actor *tgt;
    tgt = ReadActor(script);
    who = ReadActor(script);
    if (!tgt || !who) {
        return;
    }
    Pos3W p, q;
    Pos3W *out = &q;
    Actor_GetHeadPos(who, &p);
    Vec3_Copy(out, &p);
    Actor_LookAtActor(tgt, out, who->id);
}

FORCE_INLINE void TurnToActorOutOfView(Script *script, int *pc)
{
    Actor *who;
    who = 0;
    float *turnSpeed;
    Actor *tgt;
    tgt = 0;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&turnSpeed);
    tgt = ReadActor(script);
    who = ReadActor(script);
    if (!who || !tgt) {
        return;
    }
    Vec3WA delta;
    Vec3WA pa, pb;
    Actor_GetPos(tgt, (Pos3W *)&pa);
    Actor_GetPos(who, (Pos3W *)&pb);
    float angleDiff;
    Vec3_Sub((int)((Pos3W *)&pb), (Vec3 *)&delta, (Pos3W *)&pa);
    angleDiff = 0;
    pa = delta;
    angleDiff = Angle_AbsDiffRad(sceVfpuScalarAtan2(pa.x, pa.z), tgt->returnYaw);
    SetResult(script, 0);
    if (fabs(angleDiff) > 1.0471976f) {
        int r;
        r = Actor_TurnTowardPosition(tgt, (Pos3W *)&pb, *turnSpeed);
        SetResult(script, r);
    }
}

FORCE_INLINE void StartLookAtActor(Script *script)
{
    Actor *who;
    who = 0;
    script->pc = 1 + script->pc;
    who = 0;
    Actor *tgt;
    tgt = ReadActor(script);
    who = ReadActor(script);
    if (!tgt || !who) {
        return;
    }
    Pos3W p, q;
    Pos3W *out = &q;
    Actor_GetHeadPos(who, &p);
    Vec3_Copy(out, &p);
    Actor_StartLookAtActor(tgt, out, who->id);
}

FORCE_INLINE void EnableLookPitch(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_EnableLookPitch(act);
}

FORCE_INLINE void DisableLookPitch(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_DisableLookPitch(act);
}

FORCE_INLINE void EnableLookYaw(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_EnableLookYaw(act);
}

FORCE_INLINE void DisableLookYaw(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_DisableLookYaw(act);
}

FORCE_INLINE void ClearLookAtHold(Script *script)
{
    script->pc += 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_ClearLookAtHold(act);
}

FORCE_INLINE void SetLookAtHold(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act != 0)
        Actor_SetLookAtHold(act);
}

FORCE_INLINE void EnableLookBody(Script *script, int *pc)
{
    script->pc = 1 + pc;
    Actor *act = ReadActor(script);
    if (act != 0)
        Actor_EnableLookBody(act);
}

FORCE_INLINE void DisableLookBody(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_DisableLookBody(act);
}

FORCE_INLINE void DisableLookAt(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act)
        Actor_DisableLookAt(act);
}

FORCE_INLINE void EnableLookAt(Script *script, int *pc)
{
    script->pc = pc + 1;
    Actor *act = ReadActor(script);
    if (act) {
        Actor_EnableLookAt(act);
    }
}

FORCE_INLINE void SetAiGoal(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByKind(*a);
    if (act)
        act->aiGoal = *script->pc;
    script->pc += 1;
}

FORCE_INLINE void SetBlinkMode(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        Actor_SetBlinkMode(act, *a);
    SkipName(script);
}

FORCE_INLINE void SetRespawnEvent(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    int kind = *a;
    Actor *act;
    act = Actor_FindByKind(kind);
    if (act)
        act->respawnEvent = *b;
}

FORCE_INLINE void SetAiEvents(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act != 0) {
        act->aiEvents |= *a;
    }
    SkipName(script);
}

FORCE_INLINE void ClearAiEvents(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act;
    act = Actor_FindByName((const char *)script->pc);
    if (act)
        act->aiEvents &= ~*a;
    SkipName(script);
}

FORCE_INLINE void SetContextActor(Script *script, int *pc)
{
    Actor *act;
    act = Actor_FindByName((const char *)(1 + pc));
    int *name;
    if (act != 0) {
        ScriptContext_SetActor(act);
        pc = script->pc;
        name = pc + 1;
    } else {
        ScriptContext_SetActor(0);
        pc = script->pc;
        name = pc + 1;
    }
    int len;
    len = strlen((const char *)name) + 1;
    pc += STRING_WORDS(len) + 1;
    script->pc = pc;
}

FORCE_INLINE void TurnToCurrentTrigger(Script *script, int *pc)
{
    float *t;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
    Actor *act = ReadActor(script);
    AreaShape *area = (AreaShape *)AreaShape_FindById((int)FieldTrigger_GetCurrentId());
    SetResult(script, 0);
    if (!area || !act) {
        return;
    }
    int r = Actor_TurnTowardPosition(act, (Pos3W *)&area->shape->position, *t);
    SetResult(script, r);
}

FORCE_INLINE void SetParamLevel(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = ReadActor(script);
    if (act) {
        Chara_SetParamLevel(act, *a);
    }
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
    Actor *act = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    if (act)
        Actor_ClearFollow(act);
}

FORCE_INLINE void FollowPath(Script *script, int *pc)
{
    Actor *act;
    int *text;
    text = 0;
    act = Actor_FindByName((const char *)(pc + 1));
    text = script->pc;
    int nameLength;
    nameLength = strlen((const char *)(1 + text)) + 1;
    text += STRING_WORDS(nameLength) + 1;
    int len;
    script->pc = text;
    len = strlen(script->str) + 1;
    script->pc = text + ((3 + len) & ~3) / 4;
    if (0 != act) {
        Actor_SetPosByName(act, (const char *)text, *(float *)script->pc, script->pc[1]);
    }
    script->pc = 2 + script->pc;
}

FORCE_INLINE void PlaceAtPosition(Script *script, int *pc)
{
    int len;
    Actor *act;
    int mask = 0;
    act = Actor_FindByName((const char *)(pc + 1));
    pc = script->pc;
    len = strlen((const char *)(1 + pc)) + 1;
    len += 3;
    mask = ~3;
    pc += (len & ~3) / 4 + 1;
    script->pc = pc;
    if (act != 0) {
        const Pos3W *v_src;
        v_src = 0;
        Pos3W v;
        v_src = (Pos3W *)script->pc;
        Pos3W *pk_v;
        pk_v = &v;
        pk_v = 0;
        v.x = v_src->x;
        v.y = v_src->y;
        v.z = v_src->z;
        Actor_SetPosVec(act, &v);
        Actor_SetRotY(act, ((float *)script->pc)[3] * 0.017453292f);
        Actor_UpdateGround(act);
        Actor_SyncLookAt(act);
        act->moveFlags &= mask;
        act->footprintDelay = 4;
        act->moving = 0;
    }
    script->pc += 4;
}

FORCE_INLINE void MoveToPosition(Script *script, int *pc)
{
    float *at;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&at);
    Actor *act;
    act = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (act) {
        const Pos3W *v_src;
        v_src = (Pos3W *)script->pc;
        Pos3W v;
        v.x = v_src->x;
        v.y = v_src->y;
        v.z = v_src->z;
        Actor_MoveTo(act, &v, *at);
    }
    script->pc += 3;
}

FORCE_INLINE void TurnToYaw(Script *script, int *pc)
{
    float *t1;
    float *zt2;
    script->pc = Script_ReadOpOperands2(script, pc, (int **)&t1, (int **)&zt2);
    Actor *act = ReadActor(script);
    SetResult(script, 0);
    if (!act)
        return;
    int r = Actor_TurnToRad(act, *t1 * 0.017453292f, *zt2);
    SetResult(script, r);
}

FORCE_INLINE void MoveByOffset(Script *script, int *pc)
{
    float *t;
    script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
    Actor *act = ReadActor(script);
    if (act) {
        const Pos3W *v_src = (Pos3W *)script->pc;
        Pos3W v;
        Pos3W *pk_v = &v;
        v.x = v_src->x;
        v.y = v_src->y;
        v.z = v_src->z;
        Vec3_AddTo((Vec3W *)&v, (Vec3W *)(&(*(Pos3W *)&act->position)));
        Actor_MoveTo(act, &v, *t);
    }
    script->pc += 3;
}

FORCE_INLINE void TurnByAngle(Script *script, int *pc)
{
    float *t1;
    float *zt2;
    script->pc = Script_ReadOpOperands2(script, pc, (int **)&t1, (int **)&zt2);
    Actor *act = ReadActor(script);
    SetResult(script, 0);
    if (!act)
        return;
    int r = Actor_TurnToRad(act, Actor_GetYaw(act) + *t1 * 0.017453292f, *zt2);
    SetResult(script, r);
}

FORCE_INLINE void TurnToMarker(Script *script, int *pc, int *&a)
{
    float *t;
    script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
    Actor *act;
    act = ReadActor(script);
    void *spawn;
    spawn = (void *)BgField_GetDesign();
    SetResult(script, 0);
    if (!spawn || !act) {
        return;
    }
    int startMarkerId;
    startMarkerId = 0;
    startMarkerId = *a;
    DesignMarker *marker;
    marker = DesignData_FindStartMarker((DesignData *)spawn, startMarkerId);
    if (0 == marker) {
        return;
    }
    int r;
    r = Actor_TurnTowardPosition(act, (Pos3W *)&marker->position, *t);
    SetResult(script, r);
}

FORCE_INLINE void SendAiEvent(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = ReadActor(script);
    if (act) {
        act->aiEvents |= 0x800000;
        act->aiEventId = *a;
    }
}

FORCE_INLINE void SetPatrolPoint(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = ReadActor(script);
    if (act)
        act->patrolPoint = *a;
}

FORCE_INLINE void MakePartners(Script *script, int *pc)
{
    Actor *a1 = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    Actor *a2;
    a2 = Actor_FindByName((const char *)script->pc);
    SkipName(script);
    if (!a1 || !a2)
        return;
    a1->partner = a2;
    a2->leader = a1;
    a1->flags |= 0x4000;
    a1->flags |= 0x10000;
}

FORCE_INLINE void PlaceAtReturn(Script *script, int *pc)
{
    Actor *act = Actor_FindByName((const char *)(pc + 1));
    SkipOpAndName(script);
    if (act) {
        Actor_SetPosVec(act, &(*(Pos3W *)&act->returnPos));
        Actor_SetRotY(act, act->returnYaw);
        act->footprintDelay = 4;
    }
}

FORCE_INLINE void SetHair(Script *script, int *pc, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    Actor *act = ReadActor(script);
    if (act)
        Actor_SetHair(act, *a, *b);
}

FORCE_INLINE void IsPartyDown(Script *script)
{
    Actor *actor = (Actor *)Party_IsDown();
    SetResult(script, (int)actor);
    script->pc += 1;
}

FORCE_INLINE void StartFadeFrom(Script *script, int *pc, int *&a, int *&b, int *&c, int *&d)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    script->pc = Script_ReadOperand(script, script->pc, &d);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act) {
        Actor_StartFadeFrom(act, *a, *b, *c, *d);
    }
    SkipName(script);
}

FORCE_INLINE void RespawnServant(Script *script)
{
    int id = g_Save.servantId;
    if (id != -1) {
        int k = CharaParam_FindIndex(id);
        void *pp = g_Save.servantParam;
        void *x = Actor_FindById(id);
        if (x)
            Chara_ReleaseResources((Actor *)x, 1);
        FreeCharaData(id);
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(0, 1, id, 1, -1, k, 1, pp, 1, 1, g_Save.servantCostume, 1, -1, 0, 0, 0, 0, 0, 0);
    }
    script->pc += 1;
}

FORCE_INLINE void StartTint(Script *script, int *pc, int *&a, int *&b, int *&c, int *&d)
{
    script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    script->pc = Script_ReadOperand(script, script->pc, &d);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        Actor_StartTint(act, *a, *b, *c, *d);
    SkipName(script);
}

FORCE_INLINE void SpawnNpcPack(Script *script, int *pc)
{
    int kind;
    kind = pc[2];
    int x;
    x = pc[4];
    int valueArg;
    int optionArg;
    optionArg = pc[6];
    valueArg = pc[8];
    int flag = pc[10];
    script->pc += 11;
    int charaId;
    charaId = Chara_FindIdByName((const char *)script->pc);
    int shouldSpawn = 1;
    if (CharaId_IsServant(charaId) && g_Save.servantId != charaId) {
        shouldSpawn = 0;
    }
    int n = optionArg;
    if (shouldSpawn != 0) {
        int f;
        f = flag != 0;
        if (-1 == optionArg) {
            n = 1;
        }
        if (g_ScriptContext.spawnVariant < 0) {
            CharaPack_Spawn(1, kind, charaId, 4, x, CharaParam_FindIndex(charaId), 1, 0, n, 0, valueArg, 1, -1, 0, 0, 0,
                0, 0, (unsigned char)f);
        } else {
            CharaPack_Spawn(1, kind, charaId, 4, x, CharaParam_FindIndex(charaId), 1, 0, n, 0, valueArg,
                g_ScriptContext.spawnVariant, -1, 0, 0, 0, 0, 0, (unsigned char)f);
            g_ScriptContext.spawnVariant = -1;
        }
    }
    SkipName(script);
}

FORCE_INLINE void SpawnPartyPacks(Script *script, int *pc)
{
    int kind;
    kind = pc[2];
    int zr1;
    zr1 = pc[4];
    int id1;
    id1 = pc[6];
    int ab2 = pc[8];
    int c10;
    c10 = pc[10];
    int mode2;
    int id2, m1, costume2;
    int d12;
    d12 = pc[12];
    script->pc += 13;
    int f;
    void *p1 = 0;
    f = 0;
    void *p2;
    p2 = 0;
    int mode1;
    if (0 == kind) {
        id1 = g_Save.playerId;
        id2 = g_Save.servantId;
        p1 = &g_Save.masterId;
        p2 = &g_Save.servantParam;
        m1 = g_Save.playerOutfit;
        costume2 = g_Save.servantCostume;
        mode1 = 0;
        int secondMode = 1;
        mode2 = secondMode;
    } else {
        id2 = ab2;
        costume2 = d12;
        m1 = c10;
        mode2 = 3;
        mode1 = 2;
        if (id1 != -1) {
            g_ScriptPlayerId = id1;
        }
        if (id2 != -1) {
            g_ScriptServantId = id2;
        }
        f = 1;
    }
    int k1;
    k1 = CharaParam_FindIndex(id1);
    int paramIdx2;
    paramIdx2 = CharaParam_FindIndex(id2);
    if (-1 != id1) {
        void *fieldScene;
        fieldScene = (void *)Field_Get();
        if (fieldScene == 0) {
            CharaPack_Spawn(kind, kind * 2, id1, mode1, -1, k1, 1, p1, 1, 1, m1, 1, zr1, 0, 0, 0, 0, 0, f);
        } else if (FieldScene_GetAreaId((FieldScene *)fieldScene) == 0x45) {
            CharaPack_Spawn(kind, 2 * kind, id1, mode1, -1, k1, 1, p1, 1, 1, m1, 2, zr1, 0, 0, 0, 0, 0, f);
        } else {
            CharaPack_Spawn(kind, 2 * kind, id1, mode1, -1, k1, 1, p1, 1, 1, m1, 1, zr1, 0, 0, 0, 0, 0, f);
        }
    }
    if (id2 != -1) {
        CharaPack_Spawn(kind, kind * 2 + 1, id2, mode2, -1, paramIdx2, 1, p2, 1, 1, costume2, 1, -1, 0, 0, 0, 0, 0, f);
    }
}

FORCE_INLINE void SetScale(Script *script, int *pc)
{
    float r = *(float *)(pc + 1);
    int *name = pc + 2;
    Actor *act;
    act = Actor_FindByName((const char *)name);
    if (act)
        Actor_SetScale(act, r);
    int *p = script->pc + 2;
    script->pc = p;
    int n = strlen((const char *)name) + 1;
    script->pc = p + ((3 + n) & ~3) / 4;
}

FORCE_INLINE void PlayMotionRange(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(n);
    int *p = script->pc;
    int k;
    k = p[1];
    float x = ((float *)p)[2];
    float y = ((float *)p)[3];
    float z = ((float *)p)[4];
    int w = p[5];
    float q = ((float *)p)[6];
    Actor *act = Actor_FindByName((const char *)name);
    if (act)
        MotionSet_PlayRange(act->motionSet, -1, k, 1, w, 0, y, z, x, q);
    script->pc += 7;
}

FORCE_INLINE void SetNoCollide(Script *script, int *pc)
{
    int v = pc[2];
    script->pc = pc + 3;
    Actor_SetNoCollideByName((const char *)script->pc, v);
    SkipName(script);
}

FORCE_INLINE void SetEyeTexture(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen(script->str + 4) + 1;
    script->pc = pc + STRING_WORDS(n);
    int v = script->pc[1];
    Actor *act = Actor_FindByName((const char *)name);
    if (act != 0) {
        Actor_SetEyeTexture(act, v);
        Actor_UpdateMouth(act);
    }
    script->pc += 2;
}

FORCE_INLINE void SetMouthTexture(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen(script->str + 4) + 1;
    script->pc = pc + STRING_WORDS(n);
    int v = script->pc[1];
    Actor *act = Actor_FindByName((const char *)name);
    if (act) {
        Actor_SetMouthTexture(act, v);
        Actor_UpdateMouth(act);
    }
    script->pc += 2;
}

FORCE_INLINE void StartOverlay(Script *script, int *pc)
{
    int v1 = pc[2];
    int av2 = pc[4];
    int av3 = pc[6];
    int v4 = pc[8];
    script->pc = pc + 9;
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        Actor_StartOverlay(act, v1, av2, av3, v4);
    SkipName(script);
}

FORCE_INLINE void ChangeOutfit(Script *script, int *pc)
{
    int v;
    v = pc[2];
    Actor *act = Actor_FindByName((const char *)(3 + pc));
    if (act != 0) {
        int group = act->group;
        int slot = act->kind;
        int id = act->id;
        int linkId = act->linkId;
        int k = CharaParam_FindIndex(id);
        int mode;
        mode = -1;
        void *pp;
        pp = 0;
        Pos3W pos, rot;
        Vec3_CopyIfSet(&pos, Actor_BackupPos(act));
        Vec3_CopyIfSet(&rot, Actor_GetRotation(act));
        void *y;
        Chara_ReleaseResources(act, 1);
        y = CharaData_Find(id);
        if (0 != y) {
            CharaData_Free((CharacterData *)y);
        }
        if (!slot) {
            pp = &g_Save.masterId;
            g_Save.playerOutfit = v;
            mode = 0;
        } else if (slot == 1) {
            pp = g_Save.servantParam;
            g_Save.servantCostume = v;
            mode = 1;
        } else if (2 == slot) {
            mode = 2;
        } else if (slot == 3) {
            mode = 3;
        } else if (slot > 3) {
            mode = 4;
        }
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(group, slot, id, mode, linkId, k, 1, pp, 1, 1, v, 1, -1, 0, 0, 0, 0, 0, 0);
        CharaPack_SetPosition(slot, &pos);
        CharaPack_SetRotation(slot, &rot);
    }
    script->pc = script->pc + 3;
    SkipName(script);
}

FORCE_INLINE void TurnToPosition(Script *script, int *pc)
{
    float x;
    x = ((float *)pc)[1];
    float z;
    float y;
    y = ((float *)pc)[2];
    z = ((float *)pc)[3];
    float turnSpeed;
    turnSpeed = ((float *)pc)[4];
    int *name = pc + 5;
    script->pc = name;
    Actor *act;
    act = Actor_FindByName((const char *)script->pc);
    int *p = script->pc;
    int n = strlen((const char *)name) + 1;
    script->pc = p + STRING_WORDS(n);
    if (act) {
        Pos3W *pk_v;
        Pos3W v;
        Vec3_Set((Vec3 *)&v, x, y, z);
        pk_v = &v;
        Actor_TurnTowardPosition(act, &v, turnSpeed);
    }
}

FORCE_INLINE void LookAtPosition(Script *script, int *pc, Actor *cur)
{
    float x = ((float *)pc)[2];
    float y;
    y = ((float *)pc)[4];
    float z = ((float *)pc)[6];
    if (Actor_FindByName((const char *)(pc + 7)))
        Actor_LookAtPoint(cur, x, y, z);
    script->pc += 7;
    SkipName(script);
}

FORCE_INLINE void LookAtActorPosition(Script *script, int *pc, Actor *cur)
{
    int *first = pc + 1;
    int len;
    len = strlen(4 + script->str) + 1;
    Actor *a1;
    a1 = 0;
    pc += STRING_WORDS(len) + 1;
    a1 = 0;
    script->pc = pc;
    a1 = 0;
    Actor *a2;
    a1 = Actor_FindByName((const char *)first);
    a2 = Actor_FindByName((const char *)pc);
    if (a1 && a2) {
        float *p;
        p = (float *)Actor_BackupPos(a2);
        Actor_LookAtPoint(cur, p[0], p[1], p[2]);
    }
    SkipName(script);
}

FORCE_INLINE void PlacePartyAtMarker(Script *script, int *pc)
{
    int k = pc[2];
    script->pc = pc + 3;
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act) {
        void *spawn = (void *)BgField_GetDesign();
        if (spawn != 0) {
            DesignMarker *marker = DesignData_FindStartMarker((DesignData *)spawn, k);
            if (marker) {
                Actor_SetPosVec(act, (Pos3W *)&marker->position);
                Actor_SetRotY(act, marker->rotation.y);
                if (act->partner) {
                    float r = Actor_GetYaw(act);
                    Pos3W pos;
                    Pos3W *pk_pos = &pos;
                    Actor_GetPos(act, &pos);
                    pos.x -= sinf(r) * 1.5f;
                    pos.z -= cosf(r) * 1.5f;
                    Actor_SetPosVec(act->partner, &pos);
                    Actor_SetRotY(act->partner, r);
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
    float r = ((float *)pc)[4];
    int *name1 = pc + 5;
    script->pc = name1;
    SkipName(script);
    int *name2 = script->pc;
    Actor *a1 = Actor_FindByName((const char *)name1);
    Actor *a2 = Actor_FindByName((const char *)name2);
    if (a1 && a2) {
        Pos3W v;
        v.x = ((float *)Actor_BackupPos(a2))[0] + x;
        v.y = ((float *)Actor_BackupPos(a2))[1] + y;
        v.z = ((float *)Actor_BackupPos(a2))[2] + z;
        Actor_SetPosVec(a1, &v);
        Pos3W rr(0.0f, r * 0.017453292f, 0.0f);
        Actor_SetRotationVec(a1, &rr);
    }
    SkipName(script);
}

FORCE_INLINE void SetDeathTextures(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(n);
    int v = script->pc[1];
    script->pc += 2;
    Actor *act = Actor_FindByName((const char *)name);
    if (act)
        Chara_SetDeathTextures(act->textures, v);
}

FORCE_INLINE void SpawnNpcPackOnce(Script *script, int *pc)
{
    int kind = pc[1];
    int x = pc[2];
    int m = pc[3];
    int y = pc[4];
    int q = pc[5];
    script->pc = pc + 6;
    int id = Chara_FindIdByName((const char *)script->pc);
    if (!Actor_FindByKind(kind)) {
        int ok = 1;
        if (CharaId_IsServant(id) && g_Save.servantId != id)
            ok = 0;
        if (ok) {
            if (m == -1)
                m = 1;
            if (q < 1) {
                q = 1;
            }
            CharaPack_Spawn(1, kind, id, 4, x, CharaParam_FindIndex(id), 1, 0, m, 0, y, q, -1, 0, 0, 0, 0, 0, 1);
        }
    }
    SkipName(script);
}

FORCE_INLINE void ReleaseUnusedActor(Script *script, int *pc)
{
    int kind = pc[1];
    script->pc = pc + 2;
    Actor *act = Actor_FindByKind(kind);
    if (!act)
        return;
    int id = act->id;
    int x = Actor_GetModelVariant(act);
    int y = Actor_GetVariant(act);
    Chara_ReleaseResources(act, 1);
    if (Actor_FindByIdVariant(id, x, y)) {
        return;
    }
    void *z = CharaData_FindExact(id, y, x);
    if (!z)
        return;
    CharaData_Free((CharacterData *)z);
    CharaPack_ReleaseByKind(kind);
}

FORCE_INLINE void ReplaceActor(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen((const char *)name) + 1;
    int v;
    int aw;
    Actor *act;
    script->pc = pc + STRING_WORDS(n);
    v = script->pc[1];
    aw = script->pc[2];
    script->pc = script->pc + 3;
    act = Actor_FindByName((const char *)name);
    if (act) {
        int scriptEntry = act->scriptEntry;
        int group = act->group;
        int slot = act->kind;
        int aid = act->id;
        int linkId = act->linkId;
        int k = CharaParam_FindIndex(aid);
        int z = Chara_GetLevel(act);
        unsigned char b = act->async;
        Pos3W pos, rot;
        void *pp;
        int mode;
        Effect *effects[36];
        int count;
        int i;
        unsigned char e;
        int modelVariant;
        int by;
        void *y;
        int inEvent;
        Actor *newActor;
        Vec3_CopyIfSet(&pos, Actor_BackupPos(act));
        Vec3_CopyIfSet(&rot, Actor_GetRotation(act));
        mode = -1;
        pp = 0;
        count = 0;
        memset(effects, 0, sizeof(effects));
        for (i = 0; i < FieldEffect_CountByActor((const char *)name); i++) {
            effects[count] = FieldEffect_GetByActor((const char *)name, i);
            count++;
        }
        e = CharaPack_GetAltData(aid);
        modelVariant = Actor_GetModelVariant(act);
        by = Actor_GetVariant(act);
        Chara_ReleaseResources(act, 1);
        y = CharaData_Find(aid);
        if (y != 0)
            CharaData_Free((CharacterData *)y);
        int second = 1;
        int current = slot;
        if (slot == 0) {
            pp = &g_Save.masterId;
            Var_Set(VAR_PLAYER_OUTFIT, v);
            mode = 0;
        } else if (current == second) {
            pp = g_Save.servantParam;
            Var_Set(VAR_SERVANT_COSTUME, v);
            mode = 1;
        } else if (slot == 2) {
            mode = 2;
        } else if (slot == 3) {
            mode = 3;
        } else if (slot > 3) {
            mode = 4;
        }
        if (aw < 1)
            aw = 1;
        else if (aw > 4)
            aw = 4;
        else
            aw = aw;
        void *event = (void *)Event_Get();
        inEvent = 0;
        if (event)
            inEvent = 1;
        CharaPack_ResetBySecondaryId(aid);
        CharaPack_Spawn(group, slot, aid, mode, linkId, k, 1, pp, z, 0, v, aw, -1, 0, 0, inEvent, 0, 0, b);
        newActor = Actor_FindByName((const char *)name);
        if (newActor) {
            int j;
            void *event;
            for (j = 0; j < count; j++)
                effects[j]->target = newActor;
            Actor_SetPosVec(newActor, &pos);
            Actor_SetRotationVec(newActor, &rot);
            Actor_SetScriptEntry(newActor, scriptEntry);
            event = (void *)Event_Get();
            if (event) {
                if (e == 0)
                    Event_AddActorRestore((int)event, aid, modelVariant, by);
                Event_AttachMotions((Event *)event, newActor);
            }
        }
    }
}

FORCE_INLINE void PlaceServantNearPlayer(Script *script)
{
    Actor *a1;
    a1 = 0;
    Actor *a2;
    a2 = 0;
    a1 = Actor_FindByName("player");
    a2 = Actor_FindByName("servant");
    int angleDeg;
    angleDeg = script->pc[1];
    if (a1 && a2) {
        Pos3W tmp, u, t, pos, rot, up;
        Mat4 m;
        Pos3W res;
        Vec3_CopyIfSet(&pos, Actor_BackupPos(a1));
        Vec3_CopyIfSet(&rot, Actor_GetRotation(a1));
        Vec3_Set((Vec3 *)&up, 0.0f, 0.0f, 1.0f);
        Vec3_Normalize((int)&up, (Vec3 *)&tmp);
        Mat4_Identity(&m);
        Mat4_RotateY(&m, rot.y);
        Mat4_RotateY(&m, (float)angleDeg * 3.1415927f / 180.0f);
        Vec3_Transform((Vec3 *)&up, &m, (Vec3 *)&up);
        float distance = 0.84f;
        Pos3W *result = &res;
        Vec3_Scale((int)&up, (Vec3 *)&t, -1.0f);
        Vec3_Scale((int)&t, (Vec3 *)&u, distance);
        Vec3_Add((int)&pos, (Vec3 *)result, &u);
        Actor_SetPosVec(a2, result);
        Actor_SetRotationVec(a2, &rot);
    }
    script->pc = script->pc + 2;
}

FORCE_INLINE void RequestSubMap(Script *script, int *pc, int *&a, Pos3W &servantPosition, Pos3W &servantRotation)
{
    int fieldId;
    script->pc = Script_ReadOpOperand(script, pc, &a);
    int newFieldId;
    newFieldId = 0;
    int rawFieldId = *a;
    newFieldId = rawFieldId;
    fieldId = newFieldId;
    int servantId;
    servantId = g_Save.servantId;
    if (servantId != -1) {
        Actor *actor;
        actor = (Actor *)Actor_FindById(servantId);
        if (actor) {
            Pos3W *pk_tmp;
            pk_tmp = 0;
            Pos3W tmp;
            Vec3_CopyIfSet((Pos3W *)&tmp, Actor_BackupPos(actor));
            pk_tmp = &tmp;
            servantPosition = tmp;
            Vec3_CopyIfSet((Pos3W *)&tmp, Actor_GetRotation(actor));
            servantRotation = tmp;
            Model_DeleteTextures(&actor->model);
            Chara_ReleaseResources(actor, 1);
        }
        void *y;
        y = CharaData_Find(servantId);
        if (y) {
            CharaData_Free((CharacterData *)y);
        }
        CharaPack_ReleaseByCharaId(servantId);
    }
    void *q;
    q = (void *)MyRoom_Get();
    if (0 != q) {
        MyRoom_FreeTexBank((MyRoom *)q);
    }
    Field_ReleaseMapResources();
    Field_ReleaseSubMapPak();
    Field_RequestSubMapPak((int)BgField_GetId(), -1, fieldId);
    Event_RefreshCurrentPaks(fieldId);
}

FORCE_INLINE void FinishSubMapChange(Script *script, Pos3W &servantPosition, Pos3W &servantRotation)
{
    int id;
    id = 0;
    Field_LoadMapTextures((int)BgField_GetId());
    id = g_Save.servantId;
    int paramIndex;
    int slot;
    slot = 0;
    paramIndex = CharaParam_FindIndex(id);
    slot = 1;
    int mode = -1;
    int second = g_Save.servantCostume;
    CharaPack_Spawn(0, slot, id, 1, -1, paramIndex, 1, g_Save.servantParam, 1, 1, second, 1, mode, 0, 0, 0, 0, 0, 0);
    CharaPack_SetPosition(slot, (Pos3W *)&servantPosition);
    CharaPack_SetRotation(slot, (Pos3W *)&servantRotation);
    void *q;
    q = (void *)MyRoom_Get();
    if (q != 0)
        MyRoom_LoadAssets((MyRoom *)q);
    script->pc += 1;
}

FORCE_INLINE void SwapCostumePart2(Script *script, int *pc, int *&a)
{
    int *next = Script_ReadOpOperand(script, pc, &a);
    int *arg = a;
    script->pc = next;
    int enabled = *arg;
    if (enabled) {
        Actor *actor;
        actor = (Actor *)Actor_FindById(g_Save.playerId);
        if (!actor) {
            return;
        }
        if (actor->id != 1) {
            return;
        }
        g_SavedCostumePart2 = actor->costumeTextures.part2;
        int part0;
        part0 = Actor_GetCostumePart0(actor);
        Player_SetCostume(part0, Actor_GetFemaleCostumePart1(actor), 5);
    } else {
        Actor *actor;
        actor = (Actor *)Actor_FindById(g_Save.playerId);
        if (0 == actor) {
            return;
        }
        if (actor->id != 1) {
            return;
        }
        if (Actor_GetCostumePart2(actor) != 5) {
            return;
        }
        int part0;
        part0 = Actor_GetCostumePart0(actor);
        Player_SetCostume(part0, Actor_GetFemaleCostumePart1(actor), g_SavedCostumePart2);
    }
}

FORCE_INLINE void HideChosenServant(Script *script)
{
    g_Save.chosenServantId = g_Save.servantId;
    g_Save.chosenServantCostume = g_Save.servantCostume;
    g_Save.servantId = 0x26;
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
    Actor *act = Actor_FindByName((const char *)(pc + 4));
    if (act != 0) {
        Pos3W v;
        Vec3_Set((Vec3 *)&v, x, y, z);
        Actor_SetPosVec(act, &v);
    }
    script->pc += 4;
    SkipName(script);
}

FORCE_INLINE void RespawnEnemy(Script *script, int *pc)
{
    Actor *act = Actor_FindByName((const char *)(pc + 1));
    if (act && (act->flags & 0x40000000) && act->respawnEvent != -1) {
        act->respawnTime = 0;
        Pos3W tmp;
        Pos3W *pk_tmp = &tmp;
        Sound_PlaySeAt(0x3F, (int)(Pos3W *)Vec3_CopyIfSet(&tmp, (Pos3W *)&act->spawnPos.x), 5.0f, 24.0f, 1.0f, 0.0f);
        Actor_SetPosVec(act, (Pos3W *)&act->spawnPos.x);
        Actor_SetAiState(act, 0);
        ActorMgr_Link(act);
        act->flags &= ~0x40000080;
        Actor_StartOverlay(act, 10, 3, 0, -1);
        Actor_SetAction(act, ACTION_IDLE, 0);
        Chara_SetHp(act, Chara_GetMaxHp(act));
        Chara_SetMp(act, Chara_GetMaxMp(act));
        act->fadeStep = 5;
        act->safeTime = 0;
        act->flags |= 0x2000;
        act->motionSet->flags &= ~4;
    }
    script->pc += 1;
    SkipName(script);
}

FORCE_INLINE void SetScriptEntry(Script *script, int *pc)
{
    int v;
    v = pc[1];
    Actor *act;
    act = Actor_FindByName((const char *)(pc + 2));
    if (act)
        Actor_SetScriptEntry(act, v);
    script->pc += 2;
    SkipName(script);
}

FORCE_INLINE void SetAssetFlag1(Script *script, int *pc)
{
    Actor *act = Actor_FindByName((const char *)(pc + 1));
    if (act)
        act->assetFlags = act->assetFlags | 1;
    script->pc += 1;
    SkipName(script);
}

FORCE_INLINE void SetDrawDistance(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    script->pc = q + STRING_WORDS(n);
    float f = ((float *)script->pc)[1];
    script->pc += 2;
    if (act)
        Actor_SetDrawDistance(act, f);
}

FORCE_INLINE void PlayMotionAndHold(Script *script, int *pc)
{
    int *name;
    name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    Actor *self = act;
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    int *p = q + STRING_WORDS(n);
    script->pc = p;
    int x = p[1];
    int y = p[2];
    float f = ((float *)p)[3] * 2.0f;
    script->pc = p + 4;
    if (!self) {
        return;
    }
    self->motionSet->flags &= ~1;
    self->flags |= 8;
    self->motionSet->flags |= 4;
    Actor_PlayMotionOf(self, act, x, y, f);
    self->footprintDelay = 4;
}

FORCE_INLINE void BlendMotionAndHold(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    Actor *self = act;
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    int *p = q + STRING_WORDS(n);
    script->pc = p;
    int x = p[1];
    int y = p[2];
    float f = ((float *)p)[3] * 2.0f;
    script->pc = p + 4;
    if (self == 0)
        return;
    self->motionSet->flags &= ~1;
    self->flags |= 8;
    self->motionSet->flags &= ~4;
    Actor_PlayMotionOf(self, act, x, y, f);
    self->motionSet->flags |= 4;
    self->footprintDelay = 4;
}

FORCE_INLINE void TurnToFieldObj(Script *script, int *pc)
{
    int *name1 = pc + 1;
    Actor *act = Actor_FindByName((const char *)name1);
    int *q = script->pc;
    int n = strlen((const char *)name1) + 1;
    int *p = q + STRING_WORDS(n);
    int *name2;
    name2 = p + 1;
    script->pc = p;
    int m = strlen((const char *)name2) + 1;
    script->pc = p + ((3 + m) & ~3) / 4;
    int v = script->pc[1];
    float f = ((float *)script->pc)[2];
    script->pc += 3;
    FieldObj *fieldObj = FieldObj_FindByName((const char *)name2, v);
    if (act && fieldObj)
        Actor_TurnTowardPosition(act, &fieldObj->position, f);
}

FORCE_INLINE void SetHalfSpeed(Script *script, int *pc)
{
    int kind = pc[1];
    int v = pc[2];
    Actor *act = Actor_FindByKind(kind);
    if (act) {
        float sc = 1.0f;
        if (v > 0 && v < 2)
            sc = 0.5f;
        act->baseSpeedScale = sc;
    }
    script->pc += 3;
}

FORCE_INLINE void SetRoll(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    script->pc = q + STRING_WORDS(n);
    float f = ((float *)script->pc)[1] * 0.017453292f;
    script->pc += 2;
    if (act) {
        Pos3W r;
        Pos3W *pk_r = &r;
        Vec3_CopyIfSet(&r, Actor_GetRotation(act));
        r.z = f;
        Actor_SetRotation(act, &r);
        Actor_SyncLookAt(act);
    }
}

FORCE_INLINE void SetFlag40(Script *script, int *pc)
{
    int v = pc[1];
    int *name = pc + 2;
    Actor *act = Actor_FindByName((const char *)name);
    if (act) {
        if (v) {
            act->flags = act->flags | 0x40;
        } else
            act->flags &= ~0x40;
    }
    int *p;
    p = script->pc + 2;
    script->pc = p;
    int n = strlen((const char *)name) + 1;
    script->pc = p + STRING_WORDS(n);
}

FORCE_INLINE void ReleasePackByKind(Script *script, int *pc, Actor *cur)
{
    int kind = pc[1];
    if (Actor_FindByKind(kind)) {
        Chara_ReleaseResources(cur, 1);
        FreeCharaData(cur->id);
        CharaPack_ReleaseByKind(kind);
    }
    script->pc += 2;
}

FORCE_INLINE void UnloadTitleMaster(Script *script)
{
    Actor *act = Actor_FindByName("tmaster");
    if (act != 0) {
        int id = act->id;
        CharaPack_SaveTransformById(act->kind);
        Chara_ReleaseResources(act, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    script->pc += 1;
}

FORCE_INLINE void UnloadTitleServant(Script *script)
{
    Actor *act = Actor_FindByName("tservant");
    if (act) {
        int id = act->id;
        CharaPack_SaveTransformById(act->kind);
        Chara_ReleaseResources(act, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    script->pc += 1;
}

FORCE_INLINE void SetLookAtAngles(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    int *p = script->pc;
    int n = strlen((const char *)name) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    float x = ((float *)p)[1];
    float y = ((float *)p)[2];
    float z = ((float *)p)[3];
    int i1 = p[4];
    int i2 = p[5];
    script->pc = p + 6;
    if (act)
        Actor_SetLookAtAngles(act, i1, i2, x, y, z);
}

FORCE_INLINE void KeepActive(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    int *p;
    p = script->pc;
    int n = strlen((const char *)name) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    int enable = script->pc[1];
    if (actor) {
        if (!enable) {
            actor->flags &= ~0x1000;
            actor->flags &= ~0x4000000;
        } else {
            actor->flags |= 0x1000;
            actor->flags |= 0x4000000;
        }
    }
    script->pc += 2;
}

FORCE_INLINE void ReloadScriptPlayer(Script *script)
{
    if (g_ScriptPlayerId != -1)
        CharaPack_ReloadByName(Chara_GetSlot(g_ScriptPlayerId));
    script->pc += 1;
}

FORCE_INLINE void ReloadScriptServant(Script *script)
{
    if (g_ScriptServantId != -1)
        CharaPack_ReloadByName(Chara_GetSlot(g_ScriptServantId));
    script->pc += 1;
}

FORCE_INLINE void UnloadActor(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *act = Actor_FindByName((const char *)name);
    if (act) {
        int id = act->id;
        Chara_ReleaseResources(act, 1);
        FreeCharaData(id);
        CharaPack_UnloadByCharaId(id);
    }
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    script->pc = q + STRING_WORDS(n);
    script->pc += 1;
}

FORCE_INLINE void ReloadActorPack(Script *script, int *pc)
{
    int *name = pc + 1;
    CharaPack_ReloadByName(name);
    int *q = script->pc;
    int n = strlen((const char *)name) + 1;
    script->pc = q + STRING_WORDS(n);
    script->pc += 1;
}

FORCE_INLINE void ShowShape(Script *script, int *pc)
{
    int value = pc[1];
    int *first = 0;
    int *p = pc + 1;
    first = p + 1;
    script->pc = p;
    int n = strlen((const char *)first) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    p = script->pc + 1;
    script->pc = p;
    Actor *actor = Actor_FindByName((const char *)p);
    if (actor)
        Actor_ShowShape(actor, (const char *)first, value);
    int *end = script->pc;
    int length = strlen((const char *)p) + 1;
    script->pc = end + STRING_WORDS(length);
}

FORCE_INLINE void DrainMp(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    int *p = script->pc;
    int n = strlen((const char *)name) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    int pct = script->pc[1];
    if (pct > 100)
        pct = 100;
    if (pct < -1)
        pct = 0;
    if (actor && pct > 0) {
        int hp = Chara_GetMp(actor);
        pct = (int)((float)Chara_GetMaxMp(actor) / 100.0f * (float)pct);
        if (pct < 1)
            pct = 1;
        hp -= pct;
        if (hp < 1)
            hp = 1;
        Chara_SetMp(actor, hp);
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
            Actor *act = node->actor;
            if (act) {
                act->flags |= 8;
                act->motionSet->flags |= 1;
                act->motionSet->flags &= ~4;
                Actor_PlayMotionOf(act, act, -1, act->motionMode, 0.0f);
                act->motionSet->flags |= 4;
                act->footprintDelay = 4;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void JumpIfVisible(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    int *p;
    p = script->pc;
    int n = strlen((const char *)name) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    if (actor) {
        if (!(actor->flags & 0x20))
            script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
        else
            script->pc = script->pc + 2;
    } else {
        script->pc = script->pc + 2;
    }
}

FORCE_INLINE void JumpIfHidden(Script *script, int *pc)
{
    int *name = pc + 1;
    Actor *actor = Actor_FindByName((const char *)name);
    int *p;
    p = script->pc;
    int n = strlen((const char *)name) + 1;
    p += STRING_WORDS(n);
    script->pc = p;
    if (actor) {
        if ((actor->flags & 0x20) != 0)
            script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
        else
            script->pc = script->pc + 2;
    } else {
        script->pc = script->pc + 2;
    }
}

FORCE_INLINE void IsPlayerPressingButton(Script *script)
{
    int r = 0;
    Actor *actor = (Actor *)Actor_FindById(g_Save.playerId);
    if (actor && actor->action == ACTION_PLAYER_BUTTON)
        r = 1;
    SetResult(script, r);
    script->pc += 1;
}

FORCE_INLINE void SilenceEnemySteps(Script *script)
{
    int i;
    i = 0;
    for (i = 0; i < 4; i++) {
        ActorLink *list;
        list = &g_ActorMgr[i].node;
        ActorLink *node;
        node = 0;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *act = node->actor;
            if (act && CharaId_IsEnemy(act->id))
                act->stateFlags |= 0x10000000;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void RestoreEnemySteps(Script *script)
{
    int i;
    i = 0;
    for (i = 0; i < 4; i++) {
        ActorLink *list = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = (ActorLink *)ListLink_GetNext(list); node != list; node = (ActorLink *)ListLink_GetNext(node)) {
            Actor *act = node->actor;
            if (act && CharaId_IsEnemy(act->id)) {
                act->stateFlags &= ~0x10000000;
            }
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SelectAnkle(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act)
        Actor_SelectAnkle(act, *a);
    SkipName(script);
}

FORCE_INLINE void ShowCheek(Script *script, int *pc, int *&a)
{
    script->pc = Script_ReadOpOperand(script, pc, &a);
    Actor *act = Actor_FindByName((const char *)script->pc);
    if (act != 0)
        Actor_ShowCheek(act, *a);
    SkipName(script);
}

FORCE_INLINE void SetAssetFlag4(Script *script, int *pc)
{
    int *name = pc + 1;
    int n = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(n);
    int v = script->pc[1];
    Actor *act = Actor_FindByName((const char *)name);
    if (act) {
        if (v)
            act->assetFlags |= 4;
        else
            act->assetFlags &= ~4;
    }
    script->pc += 2;
}

FORCE_INLINE void PlaceSpawnedPlayer(Actor *player, int *&kind, int *&entryPoint)
{
    int markerId = g_GameState.entryPoint;
    void *spawn = (void *)BgField_GetDesign();
    player->flags |= 0x5000;
    if (*kind == 1)
        player->flags |= 0x800000;
    if (0 == *kind && (0x800 & g_GameState.flags)) {
        Pos3W p;
        p.x = g_Save.resumeX;
        p.y = g_Save.resumeY;
        p.z = g_Save.resumeZ;
        Actor_SetPosVec(player, &p);
        Actor_SetRotY(player, g_Save.resumeYaw);
        g_GameState.flags = g_GameState.flags & ~GAME_RESUME_POSITION;
    } else if (spawn != 0) {
        if (*entryPoint != -1) {
            int wanted = *entryPoint;
            markerId = wanted;
        }
        DesignMarker *marker;
        marker = DesignData_FindStartMarker((DesignData *)spawn, markerId);
        if (0 != marker) {
            Actor_SetPosVec(player, (Pos3W *)&marker->position);
            Actor_SetRotY(player, marker->rotation.y);
        } else {
            Pos3W z;
            Pos3W *pk_z = &z;
            Vec3_Set((Vec3 *)&z, 0.0f, 0.0f, 0.0f);
            Actor_SetPosVec(player, &z);
            Actor_SetRotY(player, 0.0f);
        }
    }
    Actor_SyncLookAt(player);
    player->footprintDelay = 4;
    if ((g_GameState.flags & GAME_DUNGEON) && 0 == *kind) {
        Pos3W pos;
        Pos3W *pk_pos = &pos;
        Actor_GetPos(player, &pos);
        BgField_UpdateCurrentVisibility(&pos);
    }
}

FORCE_INLINE void PlaceBehindPlayer(Actor *player, Actor *servant)
{
    float r;
    r = Actor_GetYaw(player);
    servant->leader = player;
    Pos3W pos;
    Pos3W *pk_pos = &pos;
    player->partner = servant;
    Actor_GetPos(player, &pos);
    pos.x = pos.x - sinf(r) * 1.5f;
    pos.z = pos.z - cosf(r) * 1.5f;
    Actor_SetPosVec(servant, &pos);
    Actor_SetRotY(servant, r);
    Actor_SyncLookAt(servant);
    servant->flags |= 0x10000;
    servant->footprintDelay = 4;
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
        SetResult(script, (int)act);
        SkipOpAndName(script);
        break;
    }
    case 1: {
        Actor *act = Actor_FindTargetableByName((const char *)(pc + 1));
        SetResult(script, (int)act);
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
        SetResult(script, (int)act);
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
        pc += ((3 + n) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 17: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        int m1;
        m1 = -1;
        int costume2;
        costume2 = -1;
        void *p1;
        p1 = 0;
        void *p2 = 0;
        int id1, id2;
        if (0 == *a) {
            id1 = g_Save.playerId;
            id2 = g_Save.servantId;
            p1 = &g_Save.masterId;
            p2 = &g_Save.servantParam;
            m1 = g_Save.playerOutfit;
            costume2 = g_Save.servantCostume;
        } else {
            id1 = *c;
            int rawId2;
            rawId2 = *d;
            id2 = rawId2;
        }
        int k1;
        k1 = CharaParam_FindIndex(id1);
        int k2 = CharaParam_FindIndex(id2);
        if (id1 != -1) {
            cur = Chara_LoadModel(*a, *a * 2, id1, -1, k1, 1, (int)p1, 1, 1, m1, 1, 0, 0, 0, 0);
            if (cur != 0) {
                PlaceSpawnedPlayer(cur, a, b);
            }
        }
        if (id2 == -1) {
            break;
        }
        Actor *act2 = Chara_LoadModel(*a, *a * 2 + 1, id2, -1, k2, 1, (int)p2, 1, 1, costume2, 1, 0, 0, 0, 0);
        if (0 == act2) {
            break;
        }
        if (g_GameState.flags & GAME_DUNGEON) {
            if (cur) {
                PlaceBehindPlayer(cur, act2);
            }
            if (g_GameState.flags & GAME_DUNGEON) {
                Chara_FillMp(act2, 1, 0);
            } else
                Chara_FillMp(act2, 0, 0);
            act2->flags = act2->flags | 0x801000;
        } else {
            Actor *actor = (Actor *)Chara_GetSlot(id2);
            Chara_FillMp(act2, 0, 0);
            if (actor != 0) {
                Actor_ShowByName((const char *)actor, 0);
            }
        }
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
        if (act != 0) {
            if (!(act->motionSet->flags & 2))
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
        script->pc = script->pc + 1;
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
        PlayMotionAndHold(script, pc);
        break;
    case 153:
        BlendMotionAndHold(script, pc);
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
        SetFlag40(script, pc);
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
        Actor *actor;
        actor = (Actor *)Actor_FindById(g_Save.playerId);
        if (actor && actor->action == ACTION_PLAYER_BUTTON) {
            return 0;
        }
        script->pc = script->pc + 1;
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
        SetAssetFlag4(script, pc);
        break;
    case 184:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Player_SetAccessoryFlags(*a, *b);
        break;
    }
    return script->pc;
}
