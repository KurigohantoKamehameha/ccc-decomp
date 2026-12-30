#include "game/force_inline.h"
#include "game/battle_param.h"
#include "game/battle_unit.h"
#include "game/action_funcs.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/array_funcs.h"
#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_skills.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_unit_globals.h"
#include "game/bg_field_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"
#include "game/cha_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_sound_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/hit_effect_params.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mat4_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/motion_set_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/rng.h"
#include "game/script.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_motion_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/types.h"
#include "game/unit_events.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern void BattleUnit_GetEffectMatrix(Mat4 *m, BattleUnit *unit, int kind, Pos3W *out);
void BattleProp_SetMatrix(int, Mat4A *);
extern const char s_chr_s_0004_mob[1], s_chr_s_0004_1d_mob[1], s_effect_battle_eb_sp_s_efp[1],
    s_battle_interface_s_hougu_dat[1], s_battle_interface_s_hougu_mob[1], s_battle_interface_s_0001_txb[1],
    s_pack_btl_s_1d_hougu[1], s_pack_btl_s_hougu[1], s_battle_Script_chr_s_chrAct_dat[1], s_effect_battle_eb_s_efp[1],
    s_chr_kia_kia_skull_psp_Im[1], s_chr_kia_kia_skull_mob[1], s_chr_kia_kia_skull_Imta[1];
extern char s_e_shi_M[1], s_e_shi_M_IES_CULL_NONE[1];
}

void *BattleUnit_GetMasterOrServant(BattleUnit *unit, int wantsServant)
{
    int actor = (int)unit->actor;
    void *result = 0;
    switch (wantsServant) {
    case 0:
        if (!Chara_GetKind((Actor *)actor))
            result = unit;
        else
            result = unit->master;
        break;
    case 1:
        if (!Chara_GetKind((Actor *)actor))
            result = unit->servant;
        else
            result = unit;
        break;
    }
    return result;
}

void BattleUnit_DrawShadow(Actor *actor)
{
    if (!actor)
        return;
    Actor_DrawBlobShadow(actor, 1, 0.0f);
}

int BattleUnit_HasShadow(int state, int hidden)
{
    if (state != 0x1F || hidden == 0)
        return 1;
    return 0;
}

int BattleUnit_UpdateHouguLoad(BattleUnit *unit)
{
    char path[0x100];
    if (unit->active)
        return Sound_GetAt3State(1) != 1;
    if (!Pak_PendingCount()) {
        BattleEffect_LoadHouguFields();
        int variant = -1;
        if (unit->actor)
            variant = Actor_GetVariant(unit->actor);
        int charaId = unit->GetKind();
        if (unit->kind == CHARA_CASTER_3) {
            charaId = 0x13;
            variant = 1;
        } else if (unit->kind == CHARA_ARCHER_3) {
            charaId = 0x12;
            variant = 1;
        }
        if (variant < 0)
            sprintf(path, s_chr_s_0004_mob, Chara_GetName(charaId));
        else
            sprintf(path, s_chr_s_0004_1d_mob, Chara_GetName(charaId), variant);
        int motionPak = (int)MotionPak_Load(path, 0);
        MotionSet_SetPak(unit->actor->motionSet, 3, motionPak);
        sprintf(path, s_effect_battle_eb_sp_s_efp, Chara_GetName(charaId));
        void *effectPack = (void *)(unit->houguPack = (int)ObjFile_FindDataByName(path, 0, 0));
        if (effectPack)
            EffectSystem_AddPack((int)effectPack, 0, 0);
        if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) {
            sprintf(path, s_battle_interface_s_hougu_dat, Chara_GetName(charaId));
            LayoutRes_Load(path, 0x7D9, (int)1);
            sprintf(path, s_battle_interface_s_hougu_mob, Chara_GetName(charaId));
            ResTable_Add(path, 0x7D1);
            sprintf(path, s_battle_interface_s_0001_txb, Chara_GetName(charaId));
            TexBank_Load(path, 0x1F7, 0);
            Layout_Setup((Layout *)(unit->layout), 0x7D9, 0x7D1, 0x1F7, 1, 1);
        }
        int houguMotion = CharaId_GetHouguMotion(unit->kind);
        if (houguMotion == -1)
            return 1;
        BattleUnit_PlayVoice(unit, houguMotion, 0);
        unit->active = 1;
    }
    return 0;
}

void BattleUnit_ReleaseHougu(BattleUnit *unit)
{
    if (unit->actor->motionSet->paks[3]) {
        MotionPak_Release((MotionPak *)(unit->actor->motionSet->paks[3]));
        MotionSet_SetPak(unit->actor->motionSet, 3, 0);
        unit->actor->motionSet->paks[3] = 0;
    }
    if (unit->houguPack) {
        BattleUnit_DeleteEffects(unit, 1);
        EffectSystem_RemovePack((int)unit->houguPack);
        File_Free((void *)unit->houguPack);
        unit->houguPack = 0;
    }
    if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) {
        Layout_Release((Layout *)unit->layout);
        TexBank_Free(0x1F7);
        ResTable_Remove(0x7D1);
        LayoutRes_Unload(0x7D9);
        Sound_StopVoice(g_Sound, 1, 0);
    }
    ObjFile_ReleaseByFlags(0x200, 0);
    Actor *actor = unit->actor;
    unit->active = 0;
    Model *model = &actor->model;
    model->motion = 0;
    model->nextMotion = 0;
}

void BattleUnit_UpdateScript(BattleUnit *unit)
{
    ScriptContext_SetActor(unit->actor);
    if (unit->script) {
        Script_Update(unit->script, 1);
    }
    BattleUnit_ApplyFieldTint(unit);
}

void BattleUnit_GetForward(BattleUnit *battleUnit, Vec3 *out)
{
    BattleUnit **pp = (BattleUnit **)battleUnit;
    Mat4 matrix = (*(Mat4 *)&(*pp)->effectIds[4][11]);
    float x = matrix.m[8], y = matrix.m[9], z = matrix.m[10];
    out->x = x;
    out->y = y;
    out->z = z;
}

void BattleUnit_SetFoe(BattleUnit *unit, int index)
{
    Battle *battle = Battle_Get();
    if (battle)
        unit->foe = battle->unitArray.At(index);
}

void BattleUnit_SetMaster(BattleUnit *unit, int index)
{
    Battle *battle = Battle_Get();
    if (battle)
        unit->master = battle->unitArray.At(index);
}

void BattleUnit_SetServant(BattleUnit *unit, int index)
{
    Battle *battle = Battle_Get();
    if (battle)
        unit->servant = battle->unitArray.At(index);
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct X {
    int a[4];
    X();
};

int BattleUnit_LoadPropPair(BattleUnit *unit, int modelFile, int motionFile)
{
    if (!modelFile || !motionFile)
        return 0;
    unit->prop = (int)(new X);
    if (!unit->prop)
        return 0;
    if (!BattleProp_LoadModel((BattleProp *)(unit->prop), modelFile, 0.01f)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    if (!BattleProp_LoadMotions((BattleProp *)(unit->prop), (const char *)motionFile)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    return 1;
}

struct Data {
    char bytes[16];

    Data();
    static void *operator new(unsigned int size) throw();
};

inline void *Data::operator new(unsigned int size) throw()
{
    return Mem_New(size);
}

inline Data::Data()
{
    BattleProp_Ctor((BattleProp *)this);
}

int BattleUnit_LoadProp(BattleUnit *unit, int modelFile, int motionFile, float scale)
{
    if (!(modelFile | motionFile)) {
        return 0;
    }

    Data *prop = new Data;
    unit->prop = (int)prop;
    if (!prop) {
        return 0;
    }
    if (!BattleProp_LoadModel((BattleProp *)prop, modelFile, scale)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    if (motionFile && !BattleProp_LoadMotions((BattleProp *)(unit->prop), (const char *)motionFile)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    return 1;
}

void BattleUnit_DeleteProp(BattleUnit *unit)
{
    if (unit->prop == 0) {
        return;
    }
    BattleProp_FreeMotions((BattleProp *)unit->prop);
    BattleProp_FreeModel((BattleProp *)unit->prop);
    BattleProp_Dtor((void *)unit->prop, 3);
    unit->prop = 0;
}

void BattleUnit_StartFade(BattleUnit *unit, unsigned char on, int fadeFrames)
{
    if (on)
        unit->fadeFlags = unit->fadeFlags |= UNIT_FADES_IN;
    else
        unit->fadeFlags = unit->fadeFlags |= UNIT_FADES_OUT;
    unit->fadeFrames = fadeFrames;
    unit->fadeFrame = 0;
    unit->fadeKind = 0;
}

typedef struct F F;

struct F {
    char pad[0x110];
    int f;
    int g;
    int h;
    int i;
};

void BattleUnit_StartFadeOnDeath(BattleUnit *unit, unsigned char fadesIn, int frames)
{
    if (fadesIn)
        unit->fadeFlags |= UNIT_FADES_IN;
    else {
        int fadesOut = UNIT_FADES_OUT;
        unit->fadeFlags |= fadesOut;
    }
    int flags = unit->fadeFlags;
    unit->fadeFlags = flags;
    unit->fadeFrames = frames;
    unit->fadeFrame = 0;
    unit->fadeKind = 1;
}

void BattleUnit_EndTurn(BattleUnit *unit)
{
    BattleUnit_ClearTurnEffects(unit);
}

struct A {
    char p[0x14];
    int slot;
    char q[0x8DC - 0x18];
    unsigned int *model;
};

void BattleUnit_PlayMotion(BattleUnit *unit, int id, int mode)
{
    int loops = BattleMotion_IsLoop(id);
    int prev = unit->motionId;
    int blendsRoot;
    struct A *actor;
    if (mode > 0)
        loops = mode != 1;
    blendsRoot = (prev == 0x3EA) | (id == 0x3EA);
    if (prev == 0x3EA && (id == 0x3F3 || id == 0x3F2))
        blendsRoot = 0;
    if (prev == 0x640 || id == 0x640 || prev == 0x641 || id == 0x641)
        blendsRoot = 0;
    if (prev == 0x514 || id == 0x514)
        blendsRoot = 0;
    if (prev == 0x51E || id == 0x51E)
        blendsRoot = 0;
    if (prev == 0x528 || id == 0x528)
        blendsRoot = 0;
    if (prev == 0x532 || id == 0x532)
        blendsRoot = 0;
    if (prev == 0x578 || id == 0x578)
        blendsRoot = 0;
    if (prev == 0x582 || id == 0x582)
        blendsRoot = 0;
    if (prev == 0x58C || id == 0x58C)
        blendsRoot = 0;
    if (prev == 0x596 || id == 0x596)
        blendsRoot = 0;
    if (prev == 0x5A0 || id == 0x5A0)
        blendsRoot = 0;
    if (prev == 0x5AA || id == 0x5AA)
        blendsRoot = 0;
    if (prev == 0x3F2)
        blendsRoot = 0;
    actor = (A *)unit->actor;
    if (actor) {
        unit->motionId = id;
        if (loops)
            *actor->model |= 1;
        else
            *actor->model &= ~1;
        if (blendsRoot)
            *actor->model |= 4;
        else
            *actor->model &= ~4;
        MotionSet_Play((int)actor->model, -1, id, actor->slot, 0, 0.0f);
    }
}

int BattleUnit_IsMotionDone(BattleUnit *unit)
{
    int done = 1;
    if (unit->actor)
        done = Model_IsMotionDone(&unit->actor->model);
    return done;
}

void BattleUnit_StartAction(BattleUnit *unit, int action)
{
    if (action == -1 || action == 0x29)
        return;
    unit->actionAtk = BattleUnit_GetAtkForAction(unit, action);
    Script_PrepareSub(unit->script, ((const int *)unit->actions)[action]);
    Script_StopSub(unit->script, 0);
    unit->skill = -1;
    unit->pending = 0;
}

void BattleUnit_StartSkill(BattleUnit *unit, int id, SkillParams params)
{
    if (id < 0 || id >= 530)
        return;
    BattleUnit_RunSkillScript(unit, id);
    unit->skill = id;
    unit->params = params;
    unit->params.id = id;
    unit->pending = 1;
    Battle *battle = Battle_Get();
    if (battle) {
        int *actions = battle->actions;
        int action = actions[battle->actionIdx];
        if (action == 11 || action == 12) {
            if ((action == 11 && unit->side == 0) || (action == 12 && unit->side == 1))
                return;
        }
    }
    int voice = SkillData_Get28(id);
    if (voice != -1)
        BattleUnit_PlayVoice(unit, voice, 0);
}

int BattleUnit_RunSkillScript(BattleUnit *unit, int skill)
{
    BattleUnit_StartAction(unit, SkillMotion_ToAction(SkillData_Get18(skill)));
    Script_PrepareSubAt((Script *)unit->script, 0, unit->skills[skill]);
    int cost = 0;
    if (!HasEffect((Effects *)unit->effects, 27))
        cost = Skill_GetMpCost(skill, unit->actor, 0);
    Chara_AddMp(unit->actor, (int)(0u - cost));
    ++unit->uses;
    return cost;
}

struct Anim {
    char p[0x84];
    int length;
};

struct IsStateDoneCamera {
    char p[0x558];
    float time;
    Anim *anim;

    bool Late() { return (float)anim->length <= time; }

    int Done()
    {
        if (anim)
            return Late();
        return 1;
    }
};

inline int IsActorMotionDone(char *actor)
{
    return Model_IsMotionDone((Model *)(actor + 0x3F0));
}

inline int IsMotionDone(BattleUnit *unit)
{
    return IsActorMotionDone(((char *)unit->actor));
}

int BattleUnit_IsStateDone(BattleUnit *unit)
{
    int done = 1;
    switch (unit->state) {
    case 1:
        if (CharaId_HasAdvanceCam(unit->kind)) {
            int motionDone = IsMotionDone(unit);
            int cameraDone = ((IsStateDoneCamera *)g_Camera)->Done();
            done = (motionDone != 0) & (cameraDone != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            done = 0;
        break;
    case 2:
        if (CharaId_HasReturnCam(unit->kind)) {
            int motionDone = IsMotionDone(unit);
            int cameraDone = ((IsStateDoneCamera *)g_Camera)->Done();
            done = (motionDone != 0) & (cameraDone != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            done = 0;
        if (done) {
            BattleUnit_SetState(unit, 3, 0);
            done = 0;
        }
        break;
    default:
        if (unit->motionId == 0x76C) {
            if (IsMotionDone(unit)) {
                if (Battle_TestFlags(4)) {
                    BattleUnit_PlayMotion(unit, 0x4CE, 0);
                    done = 0;
                } else if (Battle_TestFlags(0x80)) {
                    BattleUnit_PlayMotion(unit, 0x4CF, 0);
                    done = 0;
                }
            } else
                done = 0;
        } else
            done = IsMotionDone(unit);
        break;
    }
    return done;
}

int BattleUnit_IsDead(BattleUnit *unit)
{
    int isDead = 0;
    int hp = Chara_GetHp(unit->actor);
    if (!(hp > 0)) {
        if (!(unit->downed != 0)) {
            isDead = 1;
        }
    }
    return isDead;
}

void BattleUnit_RefreshIdle(BattleUnit *unit)
{
    int changed = 0;
    if (unit->motionId == 1001 && BattleUnit_IsHealthy(unit) == 0)
        changed = 1;
    else if (unit->motionId == 1002 && BattleUnit_IsHealthy(unit) != 0)
        changed = 1;
    if (changed)
        BattleUnit_StartAction(unit, 0);
}

void BattleUnit_StartMotionCamera(BattleUnit *unit, int motion)
{
    int camAnim = (int)CamBank_Find((CamBank *)unit->camBank, motion);
    if (camAnim) {
        Vec3W from, to;
        float zero = 0, one = 1;
        to.x = zero;
        to.y = zero;
        to.z = one;
        BattleUnit_GetForward(unit, (Vec3 *)&from);
        float yaw = Vec3_YawDiff(&to, &from);
        GameCamera *camera = g_Camera;
        int flag = 0;
        GameCamera_SetMode(camera, 12, 0);
        camera->camAnim = camAnim;
        camera->camAnimTime = zero;
        camera->camAnimPaused = 0;
        camera->camAnimLoop = flag;
        camera->moveTarget = (*(Vec3W *)&unit->position);
        unsigned int flags = camera->flags;
        camera->moveYaw = yaw;
        camera->moveScale = one;
        flags |= CAMERA_DIRTY;
        camera->flags = camera->flags | CAMERA_DIRTY;
    }
}

void BattleUnit_SetTurnTarget(BattleUnit *unit, int turnTarget, unsigned char mode)
{
    unit->turnTarget = turnTarget;
    unit->turnMode = mode != 0;
}

void BattleUnit_StartTurn(BattleUnit *unit, int target, unsigned char track, int frames)
{
    Vec3A point, facing, normalized, current, desired;
    Vec3A first, delta, second;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    if (!BattleUnit_GetTurnTargetPos(unit, target, &point))
        return;
    unit->turnTarget = target;
    unit->turnMode = track ? 3 : 2;
    unit->moveTime = 0;
    unit->moveLength = frames;
    BattleUnit_GetForward(unit, (Vec3 *)&facing);
    Vfpu_Vec3Normalize(&first, &facing);
    const Vec3A *start = &current;
    Copy(current, first);
    Vfpu_Vec3Sub(&delta, &point, Actor_BackupPos(unit->actor));
    Copy(desired, delta);
    Vfpu_Vec3Normalize(&second, &desired);
    Copy(normalized, second);
    desired = normalized;
    unit->turnStep = Vec3_YawDiff(&desired, start) / frames;
}

struct __attribute__((aligned(16))) V {
    float x, y, z;
    int w;

    V() {}

    V(const V &o) : x(o.x), y(o.y), z(o.z) {}

    V(const Vec3WA &o) : x(o.x), y(o.y), z(o.z) {}
};

struct Cam {
    char _0[0x330];
    V target, eye;
};

inline void GetTurnTargetPosCopy(V &o, const V &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

int BattleUnit_GetTurnTargetPos(BattleUnit *unit, int kind, void *out)
{
    V *actorPosPtr;
    int found = 0;
    V cameraPos;
    V *cameraPosPtr = &cameraPos;
    switch (kind) {
    case 0:
        break;
    case 1: {
        BattleUnit *foe = unit->foe;
        if (foe) {
            V pos(foe->position);
            *((V *)out) = pos;
            found = 1;
        }
        break;
    }
    case 2: {
        int slot = -1;
        Battle *battle = Battle_Get();
        if (battle) {
            int side = unit->side;
            if (side == 0 && battle->unitArray.At(2))
                slot = 2;
            else if (side == 1 && battle->unitArray.At(3))
                slot = 3;
            else if (2 == side && battle->unitArray.At(0))
                slot = 0;
            else if (side == 3 && battle->unitArray.At(1))
                slot = 1;
        }
        if (slot != -1) {
            BattleUnit *partner;
            partner = battle->unitArray.At(slot);
            V pos(partner->position);
            *((V *)out) = pos;
            found = 1;
        }
        break;
    }
    case 3:
        *((V *)out) = *(V *)&unit->turnPoint;
        found = 1;
        break;
    case 4: {
        BattleUnit *owner = unit;
        V *backup = (V *)Actor_BackupPos(unit->actor);
        V actorPos(*backup);
        actorPosPtr = &actorPos;
        V unitPos(owner->position);
        V *unitPosPtr = &unitPos;
        if (!(actorPos.x == unitPos.x && actorPos.y == unitPos.y && actorPos.z == unitPos.z)) {
            *((V *)out) = unitPos;
            found = 1;
        }
        break;
    }
    case 5:
        GetTurnTargetPosCopy(cameraPos, ((Cam *)g_Camera)->eye);
        *((V *)out) = cameraPos;
        found = 1;
        break;
    case 6:
        GetTurnTargetPosCopy(cameraPos, ((Cam *)g_Camera)->target);
        *((V *)out) = cameraPos;
        found = 1;
        break;
    }
    return found;
}

int BattleUnit_IsTurning(BattleUnit *unit)
{
    return (unit->turnMode == 2 || unit->turnMode == 3) && unit->moveLength > 0;
}

int BattleUnit_IsActionDone(BattleUnit *unit)
{
    int result = 1;
    if (unit->actionFlags) {
        result = (unit->actionFlags & 4) != 0;
    } else {
        switch (unit->state) {
        case 6: {
            int allowed = 0;
            if (BattleMotion_IsLoop(unit->motionId)) {
                allowed = 1;
                if (unit->fadeKind == 1)
                    allowed = unit->fadeFlags == 0;
            }
            result = allowed;
            break;
        }
        case 8:
        case 34:
            if (!BattleMotion_IsLoop(unit->motionId))
                result = 0;
            break;
        default:
            if (!BattleUnit_IsStateDone(unit))
                result = 0;
            break;
        }
    }
    return result;
}

int BattleUnit_GetActionForCmd(BattleUnit *unit, int command, int variant)
{
    int result = -1;
    switch (command) {
    case 1:
        result = 8;
        break;
    case 2:
        if (variant == 1 && BattleUnit_HasAtk(unit, 1))
            result = 13;
        else if (variant == 2 && BattleUnit_HasAtk(unit, 2))
            result = 14;
        else if (unit->state == 12 && BattleUnit_HasAtk(unit, 1))
            result = 13;
        else if (unit->state == 13 && BattleUnit_HasAtk(unit, 2))
            result = 14;
        else if (BattleUnit_HasAtk(unit, 0))
            result = 12;
        break;
    case 3:
        if (variant == 1 && BattleUnit_HasAtk(unit, 9))
            result = 16;
        else if (variant == 2 && BattleUnit_HasAtk(unit, 10))
            result = 17;
        else if (unit->state == 15 && BattleUnit_HasAtk(unit, 9))
            result = 16;
        else if (unit->state == 16 && BattleUnit_HasAtk(unit, 10))
            result = 17;
        else if (BattleUnit_HasAtk(unit, 8))
            result = 15;
        break;
    case 21:
        result = 20;
        break;
    case 22:
        result = 21;
        break;
    case 23:
        result = 22;
        break;
    case 24:
        result = 23;
        break;
    case 25:
        result = 24;
        break;
    case 26:
        result = 25;
        break;
    case 27:
        result = 26;
        break;
    case 28:
        result = 27;
        break;
    case 29:
        result = 28;
        break;
    case 30:
        result = 29;
        break;
    case 31:
        result = 30;
        break;
    case 32:
        result = 31;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

void BattleUnit_SuspendStub(BattleUnit *battleUnit)
{
}

unsigned int BattleUnit_IsAtNextCmdFrame(BattleUnit *unit)
{
    bool hit = 0;
    int frame = 0;
    switch (unit->state) {
    case 9:
        frame = ((int *)unit->actionTimes)[11];
        break;
    case 10:
        frame = ((int *)unit->actionTimes)[12];
        break;
    case 12:
        frame = ((int *)unit->actionTimes)[14];
        break;
    case 13:
        frame = ((int *)unit->actionTimes)[15];
        break;
    case 15:
        frame = ((int *)unit->actionTimes)[17];
        break;
    case 16:
        frame = ((int *)unit->actionTimes)[18];
        break;
    }
    frame--;
    if (frame > 0 && frame == unit->frame)
        hit = 1;
    return hit;
}

void BattleUnit_GetBonePos(BattleUnit *unit, Vec3 *out, int kind, void *offset)
{
    Mat4 matrix;
    BattleUnit_GetEffectMatrix(&matrix, unit, kind, (Pos3W *)offset);
    float x = matrix.m[12], y = matrix.m[13], z = matrix.m[14];
    out->x = x;
    out->y = y;
    out->z = z;
}

void BattleUnit_ClearEvents(BattleUnit *unit, int unused)
{
    BattleUnit_ReleaseHougu(unit);
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
    List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
    List_ClearNoFail_0899F118((ListHead *)&unit->showEvents);
    List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->slowEvents);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
    List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&unit->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&unit->faceEvents);
    List_ClearNoFail_0899F538((ListHead *)&unit->blinkEvents);
    List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
    List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
    List_ClearNoFail_0899F718((ListHead *)&unit->fieldFadeEvents);
    List_ClearNoFail_0899F778((ListHead *)&unit->fadeEvents);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
    List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
    BattleUnit_DeleteAllEffects(unit);
    GameCamera_HaltShake(g_Camera);
    BattleUnit_Show(unit, 1, 0, 0);
    BattleUnit_Show(unit, 1, 1, 0);

    Battle *battle = Battle_Get();
    if (battle) {
        battle->timeFlags &= ~BATTLE_TIME_FROZEN;
    }
    BattleUnit_ResetWeapons(unit, 1);
    if (BattleEffect_GetFieldSlot() == 3) {
        BattleUnit_ChangeField(unit, -1, 0);
    }

    g_BattleFadeEffect->time = g_BattleFadeEffect->length = -1;

    BattleUnit_Hold(unit, 0, 0, 0);
    BattleUnit_Hold(unit, 0, 1, 0);
    BattleUnit_StartFieldFade(unit, 1, 0, 0);
    Model *model = &unit->actor->model;
    unit->fadeFlags = 0;
    model->alpha = 0xFF;
    model->flags |= MODEL_ALPHA_SET;
    BattleUnit_MoveTo(unit, 1, 0, 0, 0.0f, 0.0f, 0.0f);
    BattleUnit_StartAction(unit, 0);
    Script_Update((Script *)unit->script, 1);
}

int BattleUnit_IsGroup65Or74Or7E(BattleUnit *battleUnit)
{
    int r = 0;
    if (battleUnit->foe) {
        switch (battleUnit->foe->kind) {
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x74:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
            r = 1;
            break;
        default:
            r = 0;
            break;
        }
    }
    return r;
}

struct Tint {
    int f0;
    int color;
};

struct FieldLink {
    char pad0[0x10];
    Tint tint;
};

struct TintedModel : Model {
    void SetColor(int value)
    {
        flags |= MODEL_COLOR_SET;
        color = value;
    }

    void Blend(int target)
    {
        float rate = 0.15f;
        int from = color;
        ActorColor mixed;
        mixed.c.r = (int)((from & 0xFFu) + (int)((target & 0xFF) - (from & 0xFFu)) * rate);
        mixed.c.g = (int)(((from >> 8) & 0xFFu) + (int)(((target >> 8) & 0xFF) - ((from >> 8) & 0xFFu)) * rate);
        mixed.c.b = (int)(((from >> 16) & 0xFFu) + (int)(((target >> 16) & 0xFF) - ((from >> 16) & 0xFFu)) * rate);
        mixed.c.a = 0xFF;
        SetColor(mixed.v);
    }
};

void BattleUnit_ApplyFieldTint(BattleUnit *unit)
{
    if (unit->actor && unit->fieldLink) {
        Tint *tint = &((FieldLink *)unit->fieldLink)->tint;
        if (tint) {
            int color = tint->color;
            ((TintedModel *)&unit->actor->model)->Blend(color);
        }
    }
}

void BattleUnit_Reset(BattleUnit *unit, int side)
{
    Vec3WA zero;
    unit->side = side;
    unit->kind = -1;
    unit->role = 0;
    unit->baseId = 0x22;
    zero.x = zero.y = zero.z = 0.0f;
    unit->position = zero;
    unit->rotation = zero;
    unit->state = unit->lastState = -1;
    unit->frame = 0;
    unit->moveStart = unit->moveTarget = unit->position;
    unit->moveTime = 0;
    unit->moveLength = 0;
    unit->turnTarget = 0;
    unit->turnMode = 0;
    unit->turnPoint = zero;
    unit->turnStep = 0.0f;
    unit->foeIndex = -1;
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
    memset(&unit->ailmentFlags, 0, 0xFE4);
    unit->actionAtk = -1;
    unit->fadeFlags = 0;
    unit->fadeFrame = 0;
    unit->fadeFrames = 0;
    unit->totalDamage = unit->fadeKind = 0;
    unit->uses = 0;
    unit->f128 = -1;
    unit->savedPosition = zero;
    unit->positionSaved = 0;
    unit->speed = 2.0f;
    unit->frames = 10;
    unit->reactFlags = unit->held = 0;
    unit->condFlags = 0;
    unit->chainRateBonus = unit->chargeLevel = 0;
    unit->propVisible = 0;
    List_ClearNoFail_0899FE38((ListHead *)&unit->patterns);
    List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
    List_ClearNoFail_0899F118((ListHead *)&unit->showEvents);
    List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->slowEvents);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
    List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&unit->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&unit->faceEvents);
    List_ClearNoFail_0899F538((ListHead *)&unit->blinkEvents);
    List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
    List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
    List_ClearNoFail_0899F718((ListHead *)&unit->fieldFadeEvents);
    List_ClearNoFail_0899F778((ListHead *)&unit->fadeEvents);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
    List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
    unit->turnDamage = 0;
    unit->ready = 0;
    unit->hitCount = 0;
    unit->damageTotal = 0;
    unit->hitFlags = 0;
    unit->houguUses = 0;
    unit->active = 0;
    unit->camBank = 0;
    List_ClearNoFail_0899FEF8((ListHead *)&unit->effectHandles);
    g_UnitVoicesPlayed = 0;
}

void BattleUnit_FreeCamBank(BattleUnit *unit)
{
    g_Camera->camAnim = 0;
    CamBank_Delete((CamBank *)unit->camBank);
}

void BattleUnit_UpdateTransform(BattleUnit *unit)
{
    Vec3WA *position = &unit->position, *rotation = &unit->rotation;
    if (!unit->ready) {
        unit->actor->prevPosition = *position;
        unit->actor->prevRot = *rotation;
    }
    BattleUnit_UpdateMove(unit);
    BattleUnit_UpdateTurn(unit);
    Actor_SetPosVec(unit->actor, position);
    Actor_SetRotationVec(unit->actor, rotation);
    if (unit->ready) {
        unit->ready = 0;
        if (unit->actor)
            LookAt_SetPendingFlag1(&unit->actor->motion);
    }
}

int BattleUnit_IsMoveDone(BattleUnit *unit)
{
    int result = 0;
    switch (unit->state) {
    case 1:
        if (!CharaId_HasAdvanceCam(unit->kind) && unit->moveLength >= unit->moveTime)
            result = 1;
        break;
    case 2:
        if (!CharaId_HasReturnCam(unit->kind) && unit->moveLength >= unit->moveTime)
            result = 1;
        break;
    }
    return result;
}

void BattleUnit_UpdateMove(BattleUnit *unit)
{
    switch (unit->state) {
    case 1:
        if (!CharaId_HasAdvanceCam(unit->kind))
            BattleUnit_StepMove(unit, 0, unit->moveLength);
        break;
    case 2:
        if (!CharaId_HasReturnCam(unit->kind))
            BattleUnit_StepMove(unit, 0, unit->moveLength);
        break;
    }
}

void BattleUnit_UpdateIdleMotion(BattleUnit *unit)
{
    int current = unit->motionId;
    int motion = current;
    if (BattleMotion_IsLoop(motion) == 0 && Model_IsMotionDone(&unit->actor->model) != 0) {
        switch (unit->state) {
        case 6:
            motion = 0x3F0;
            break;
        case 34:
            motion = 0x5E7;
            break;
        }
    }
    if (current != motion) {
        BattleUnit_PlayMotion(unit, motion, 0);
    }
}

#define MOTION_ROW(state, id)                                                                                          \
    case state:                                                                                                        \
        motion = id;                                                                                                   \
        break;

int BattleUnit_PlayStateMotion(BattleUnit *unit, unsigned int k)
{
    int motion;
    unit->actionFlags = 0;
    switch (k) {
    case 0:
        motion = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
        MOTION_ROW(1, 0x3EB)
        MOTION_ROW(2, 0x3EC)
    case 3:
        motion = BattleUnit_IsHealthy(unit) ? 0x3F3 : 0x3F2;
        break;
        MOTION_ROW(4, 0x3ED)
        MOTION_ROW(6, 0x3EF)
        MOTION_ROW(7, 0x3F1)
        MOTION_ROW(8, 0x4BB)
        MOTION_ROW(9, 0x4BD)
        MOTION_ROW(10, 0x4BE)
        MOTION_ROW(11, 0x4BF)
        MOTION_ROW(12, 0x4B0)
        MOTION_ROW(13, 0x4B1)
        MOTION_ROW(14, 0x4B2)
        MOTION_ROW(15, 0x4C4)
        MOTION_ROW(16, 0x4C5)
        MOTION_ROW(17, 0x4C6)
        MOTION_ROW(18, 0x4CE)
        MOTION_ROW(19, 0x4CF)
        MOTION_ROW(20, 0x514)
        MOTION_ROW(21, 0x51E)
        MOTION_ROW(22, 0x528)
        MOTION_ROW(23, 0x532)
        MOTION_ROW(24, 0x578)
        MOTION_ROW(25, 0x582)
        MOTION_ROW(26, 0x58C)
        MOTION_ROW(27, 0x596)
        MOTION_ROW(28, 0x5A0)
        MOTION_ROW(29, 0x5AA)
        MOTION_ROW(30, 0x514)
        MOTION_ROW(31, 0x640)
        MOTION_ROW(32, 0x640)
        MOTION_ROW(33, 0x5DC)
        MOTION_ROW(34, 0x5E6)
        MOTION_ROW(35, 0x5E8)
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        motion = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
    default:
        motion = 0x3E8;
        break;
    }
    return motion;
}

#undef MOTION_ROW

bool BattleUnit_IsHealthy(BattleUnit *unit)
{
    bool result = true;
    Battle *battle = Battle_Get();
    if (!battle)
        return true;
    if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
        return true;
    const unsigned char *enabled = (const unsigned char *)battle + 0x3FC;
    if (enabled[unit->side])
        return true;
    if (unit->side == 1 && (battle->flags & BATTLE_ENEMY_UNDYING))
        return true;
    if (Chara_GetKind(unit->actor) == 1 && unit->kind != 47) {
        if (Chara_GetHpPercent(unit->actor) <= 30.0f)
            result = false;
    }
    return result;
}

void BattleUnit_StartSupport(BattleUnit *unit, Action action)
{
    if (action.source.kind == -1)
        return;
    if (action.source.kind == ACTION_SOURCE_ITEM && (action.source.category == -1 || action.source.item == -1))
        return;
    if (action.source.kind == ACTION_SOURCE_SKILL && action.source.skill == -1)
        return;
    unit->support = action;
    switch (action.source.kind) {
    case ACTION_SOURCE_ITEM: {
        BattleUnit_StartAction(unit, 33);
        int kind = action.source.category;
        int item = action.source.item;
        int index = Item_GetScriptIndex(kind, item);
        if (index != -1)
            Script_PrepareSubAt((Script *)unit->script, 0, unit->items[index]);
        Inventory_Add(kind, item, -1);
        char *entry = (char *)Item_Find(kind, item);
        if (entry) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_SetHelpText(battle->hud, (entry + 8), 0);
        }
        break;
    }
    case ACTION_SOURCE_SKILL: {
        int skill = action.source.skill;
        BattleUnit_RunSkillScript(unit, skill);
        int effect = SkillData_Get28(skill);
        if (effect != -1)
            BattleUnit_PlayVoice(unit, effect, 0);
        const char *first = ChaData_Text0(skill);
        const char *second = ChaData_Text1(skill);
        int different = strcmp(first, second) != 0;
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_SetHelpText(battle->hud, ChaData_Text1(skill), (void *)different);
        break;
    }
    }
    unit->pending = 2;
}

inline void ScaleTo(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void PutPos(const BattleUnit *battleUnit, Pos3W *rotation)
{
    rotation->x = battleUnit->position.x;
    rotation->y = battleUnit->position.y;
    rotation->z = battleUnit->position.z;
}

inline bool HasEffectBit(const int (*flags)[3], int i, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return (flags[i][word] & (1 << bit)) != 0;
}

inline bool HasEffect18(BattleUnit *unit)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasEffectBit((const int (*)[3])(unit->effects), i, 0x18))
            count++;
    return count > 0;
}

inline int ActionAtTurn(Battle *battle, int i)
{
    int *actions = battle->actions;
    actions += i;
    return *actions;
}

inline void SetMotionPaused(Actor *actor, unsigned char paused)
{
    actor->model.motionPaused = paused;
}

FORCE_INLINE void StartStepMove(BattleUnit *unit)
{
    unit->moveTime = 0;
    unit->moveLength = unit->frames;
    (unit->moveStart) = unit->position;
    if (unit->state == 1) {
        if (!CharaId_HasAdvanceCam(unit->kind)) {
            Pos3W pos, step, dir, forward;
            Pos3W *work = &forward, *posPtr = &pos;
            BattleUnit_GetForward(unit, (Vec3 *)work);
            Normalize(dir, forward);
            ScaleTo(step, dir, unit->speed);
            Add(pos, (*(Pos3W *)&unit->position), step);
            (*(Pos3W *)&unit->moveTarget) = pos;
        } else
            BattleUnit_StartMotionCamera(unit, 0x3EB);
    } else if (!CharaId_HasReturnCam(unit->kind)) {
        Pos3W pos, step, back, dir, forward;
        Pos3W *work = &forward, *posPtr = &pos;
        BattleUnit_GetForward(unit, (Vec3 *)work);
        Normalize(dir, forward);
        back.x = -dir.x;
        back.y = -dir.y;
        back.z = -dir.z;
        ScaleTo(step, back, unit->speed);
        Add(pos, (*(Pos3W *)&unit->position), step);
        (*(Pos3W *)&unit->moveTarget) = pos;
    }
}

static inline void PlayStateMotionAndVoice(BattleUnit *unit, int wantedMotion)
{
    int motion = wantedMotion;
    if (motion == 0)
        motion = BattleUnit_PlayStateMotion(unit, unit->state);
    if (motion != 0x3E8)
        BattleUnit_PlayMotion(unit, motion, 0);
    SetMotionPaused(unit->actor, 0);
    if (unit->state >= 0x24 && unit->state < 0x29)
        BattleUnit_Update(unit);
    if (unit->state == 4 && BattleUnit_IsServant(unit) && !HasEffect18(unit))
        BattleUnit_PlayActionVoice(unit, 7);
    else if (unit->state == 7 && BattleUnit_IsServant(unit))
        BattleUnit_PlayVoice(unit, 0x15, 0);
    else if (unit->state == 6)
        BattleUnit_PlayVoice(unit, 9, 0);
    if (unit->state == 4 || unit->state == 5)
        Actor_SetBlinkMode(unit->actor, 1);
    else if (unit->lastState == 4 || unit->state == 5) {
        if (Battle_Get())
            Actor_SetBlinkMode(unit->actor, 2);
        else
            Actor_SetBlinkMode(unit->actor, 0);
    }
}

FORCE_INLINE void PrepareStateChange(BattleUnit *unit, int state)
{
    if (unit->positionSaved && unit->state != state && Battle_Get()) {
        (unit->position) = unit->savedPosition;
        BattleUnit_SetTurnTarget(unit, 1, 1);
        unit->positionSaved = 0;
    }

    int playsInPlace = 0;
    if (state == 0x1F) {
        int kind = unit->kind, oldState = unit->state;
        if (kind == CHARA_SABER || kind == CHARA_CASTER || kind == CHARA_CU_CHULAINN || kind == 0x16 ||
            kind == CHARA_MELTLILITH || kind == CHARA_BB || kind == CHARA_BB_MOONCANCER || kind == CHARA_PASSIONLIP ||
            kind == CHARA_KIARA || kind == CHARA_KARNA || kind == CHARA_ELIZABETH || kind == CHARA_ELIZABETH_2 ||
            kind == CHARA_GILGAMESH || kind == CHARA_ELIZABETH_PARTNER || kind == CHARA_ARCHER ||
            kind == CHARA_ARCHER_3 || kind == CHARA_CASTER_3)
            playsInPlace = 1;
        if (oldState != state)
            (*(int *)((char *)unit + 0x12A0))++;
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && state == 0x1F && unit->state != state)
        Layout_PlayMotion((Layout *)((int *)unit->layout), 0, 1, 0);
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && (state == 0x1D))
        playsInPlace = 1;
    if ((unit->kind == CHARA_ELIZABETH) && (state == 0x18 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == CHARA_ELIZABETH_2) && (state == 0x18 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == CHARA_ELIZABETH_PARTNER) && (state == 0x18 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == CHARA_CASTER) && (state == 0x1C))
        playsInPlace = 1;
    if ((unit->kind == CHARA_GILGAMESH) && (state == 0x18))
        playsInPlace = 1;
    if ((unit->kind == CHARA_PASSIONLIP) && (state == 0x18 || state == 0x19))
        playsInPlace = 1;
    if ((unit->kind == CHARA_MELTLILITH) &&
        (state == 0x14 || state == 0x15 || state == 0x18 || state == 0x19 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == CHARA_BB || unit->kind == CHARA_BB_MOONCANCER) && (state == 0x18 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == CHARA_KARNA) && (state == 0x19))
        playsInPlace = 1;
    if ((unit->kind == CHARA_KIARA) && (state == 0x18 || state == 0x19 || state == 0x1A))
        playsInPlace = 1;
    if ((unit->kind == 0x10) && (state == 0x19))
        playsInPlace = 1;
    if ((unit->kind == 0x61 || unit->kind == 0x62 || unit->kind == 0x63 || unit->kind == 0x64 || unit->kind == 0x65) &&
        (state == 0x18))
        playsInPlace = 1;
    if ((unit->kind == CHARA_SABER) && (state == 0x1A || state == 0x1B))
        playsInPlace = 1;
    if (playsInPlace && !unit->positionSaved) {
        Pos3W pos, zero;
        Pos3W *posPtr = &pos, *zeroPtr = &zero;
        unit->positionSaved = 1;
        PutPos(unit, &pos);
        (*(Pos3W *)&unit->savedPosition) = pos;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        (*(Pos3W *)&unit->position) = zero;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        (*(Pos3W *)&unit->rotation) = pos;
        Actor_SetRotationVec(unit->actor, &unit->rotation);
        BattleUnit_SetTurnTarget(unit, 0, 0);
        BattleUnit_Update(unit);
    }
}

void BattleUnit_SetState(BattleUnit *unit, int state, int motion)
{
    if (state < 0 || state >= 0x29)
        return;
    if ((state == 1 || state == 2) && (unit->kind == CHARA_KIARA || unit->kind == CHARA_BB))
        return;

    if (unit->kind == 0x19 && unit->master && unit->master->kind == 6 && unit->state == 0x1F)
        BattleUnit_Show(unit->master, 0, 0, 0);
    if (unit->kind == CHARA_CU_CHULAINN && unit->state == 0x1F && unit->foe)
        BattleUnit_ClearEvents(unit->foe, 0);
    PrepareStateChange(unit, state);
    if (unit->kind == CHARA_ARCHER && state == 0x1C) {
        Battle *battle = Battle_Get();
        if (battle) {
            int action = ActionAtTurn(battle, battle->actionIdx);
            if (action != 11 && action != 12)
                BattleUnit_Show(unit, 0, 1, 0);
        }
    }
    if (!(unit->state >= 0x24 && unit->state < 0x29))
        unit->lastState = unit->state;
    unit->state = state;
    unit->frame = 0;
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
    List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
    List_ClearNoFail_0899F118((ListHead *)&unit->showEvents);
    List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->slowEvents);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
    List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&unit->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&unit->faceEvents);
    List_ClearNoFail_0899F538((ListHead *)&unit->blinkEvents);
    List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
    List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
    List_ClearNoFail_0899F718((ListHead *)&unit->fieldFadeEvents);
    List_ClearNoFail_0899F778((ListHead *)&unit->fadeEvents);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
    List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
    unit->held = 0;
    Actor_SetSpeed(unit->actor, 1.0f);
    switch (state) {
    case 1:
    case 2:
        StartStepMove(unit);
    case 3:
        break;
    case 6:
        BattleUnit_DeleteEffects(unit, 4);
        break;
    case 8:
        if (unit->kind == CHARA_KARNA)
            BattleUnit_CreateEffect(unit, 0x336601E, 0, -1, 1, 4);
        break;
    }
    PlayStateMotionAndVoice(unit, motion);
}

inline BattleSide *SideAt(Battle *battle, int i)
{
    BattleSide *battleSide = battle->side;
    return &battleSide[i];
}

// One of these voices at random.
#define PICK_ACTION_VOICE(count, ...)                                                                                  \
    int voices[count] = {__VA_ARGS__};                                                                                 \
    int n = count;                                                                                                     \
    voice = voices[rng.Next() % n]

int BattleUnit_PlayActionVoice(BattleUnit *unit, int mode)
{
    int kind = unit->kind;
    int result = -1, voice = result;
    bool isServant = kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH;
    int isEarly = Story_IsEarly();
    if (isServant && Flag_Get(FLAG_AI_MOTIONS_OFF))
        return result;
    Rng rng;
    switch (mode) {
    case 0:
        if (isServant) {
            PICK_ACTION_VOICE(3, 0, 1, 2);
        } else
            voice = 0;
        break;
    case 1:
        voice = 3;
        break;
    case 2:
        voice = 4;
        break;
    case 3:
        if (isServant)
            voice = isEarly ? 5 : 6;
        else
            voice = 5;
        break;
    case 12:
        if (isServant)
            voice = isEarly ? 0x27 : 0x28;
        break;
    case 4:
        if (isServant) {
            PICK_ACTION_VOICE(2, 7, 8);
        } else
            voice = 7;
        break;
    case 13:
        if (isServant)
            voice = 9;
        break;
    case 5:
        if (isServant) {
            PICK_ACTION_VOICE(5, 0, 1, 2, 10, 11);
        } else {
            PICK_ACTION_VOICE(2, 10, 0);
        }
        break;
    case 14:
        if (isServant)
            voice = 0xC;
        break;
    case 6:
        if (isServant) {
            PICK_ACTION_VOICE(3, 13, 14, 15);
        } else
            voice = 13;
        break;
    case 7: {
        bool low = false;
        Battle *battle = Battle_Get();
        if (battle && unit->side < 2) {
            if (unit->side < 2) {
                int hp = SideAt(battle, unit->side)->startHp;
                int cur = Chara_GetHp(unit->actor);
                if (cur < hp) {
                    int max = Chara_GetMaxHp(unit->actor);
                    float hpPercent = BattleUnit_GetHpPercent((float)(hp - cur), (float)max);
                    if (isServant && hpPercent >= 25.0f)
                        low = true;
                    else if (!isServant && hpPercent >= 5.0f)
                        low = true;
                }
            } else
                low = false;
        }
        if (low)
            voice = 0x13;
        else if (isServant) {
            PICK_ACTION_VOICE(3, 16, 17, 18);
        } else {
            PICK_ACTION_VOICE(2, 16, 17);
        }
        break;
    }
    }
    if (voice != -1)
        result = CharaSound_PlaySe(unit->kind, voice, 0, 0x7F, 0x40);
    return result;
}

inline int PickOfTwo(Rng &rng, int first, int second)
{
    int i = rng.Next() % 2;
    int picked;
    if (i == 0)
        picked = first;
    else
        picked = second;
    return picked;
}

inline int Is4(int id)
{
    if (id == CHARA_SABER || id == CHARA_ARCHER || id == CHARA_CASTER || id == CHARA_GILGAMESH)
        return 1;
    return 0;
}

inline int VoiceAgainstFoe(BattleUnit *unit)
{
    int voice = 0x48;
    BattleUnit *foe;
    if (unit->kind == CHARA_GAWAIN_2 && (foe = unit->foe) && foe->master && foe->GetMaster()->kind == 1)
        voice = 0x49;
    return voice;
}

// One of these voices at random.
#define PICK_VOICE(size, ...)                                                                                          \
    int voices[size] = {__VA_ARGS__};                                                                                  \
    count = size;                                                                                                      \
    voice = voices[rng.Next() % count]

#define VOICE_ROW(kind, value)                                                                                         \
    case kind:                                                                                                         \
        voice = value;                                                                                                 \
        break;

int BattleUnit_PlayVoice(BattleUnit *unit, int kind, int x)
{
    int result = -1;
    int voice = result;
    int id = unit->kind;
    int isServant = Is4(id);
    int isEarly = Story_IsEarly();
    int count;
    if (isServant && Flag_Get(FLAG_AI_MOTIONS_OFF)) {
        switch (kind) {
            VOICE_ROW(0, 0xA8)
            VOICE_ROW(1, 0xA9)
            VOICE_ROW(2, 0xAA)
            VOICE_ROW(3, 0xAB)
            VOICE_ROW(4, 0xAC)
            VOICE_ROW(5, 0xAD)
            VOICE_ROW(6, 0xAE)
            VOICE_ROW(0x2D, 0xAF)
            VOICE_ROW(0x2E, 0xB0)
            VOICE_ROW(7, unit->kind == CHARA_CASTER ? 0x32 : 0x31)
        }
        if (voice != -1)
            result = CharaSound_PlayVoice(unit->kind, voice, 0, 0x7F);
    } else {
        Rng rng;
        switch (kind) {
            VOICE_ROW(0x0, rng.Next() % 100 < 50 ? 0x21 : 0x22)
            VOICE_ROW(0x1, rng.Next() % 100 < 50 ? 0x23 : 0x24)
            VOICE_ROW(0x2, rng.Next() % 100 < 50 ? 0x25 : 0x26)
            VOICE_ROW(0x3, rng.Next() % 100 < 50 ? 0x27 : 0x28)
            VOICE_ROW(0x4, rng.Next() % 100 < 50 ? 0x29 : 0x2A)
            VOICE_ROW(0x5, rng.Next() % 100 < 50 ? 0x2B : 0x2C)
            VOICE_ROW(0x6, rng.Next() % 100 < 50 ? 0x2D : 0x2E)
            VOICE_ROW(0x2D, rng.Next() % 100 < 50 ? 0x96 : 0x97)
            VOICE_ROW(0x2E, rng.Next() % 100 < 50 ? 0x98 : 0x99)
        case 7:
            if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3)
                voice = 0x2F;
            else
                voice = rng.Next() % 100 < 50 ? 0x2F : 0x30;
            break;
            VOICE_ROW(8, 0x37)
        case 9:
            if (isServant)
                voice = isEarly ? 0x38 : 0x39;
            else
                voice = 0x38;
            break;
        case 0xA:
            if (isServant)
                voice = PickOfTwo(rng, 0x3A, 0x3B);
            break;
            VOICE_ROW(0x18, 0xB4)
            VOICE_ROW(0x17, 0xB3)
            VOICE_ROW(0xB, 0xB1)
            VOICE_ROW(0xC, 0xB2)
            VOICE_ROW(0x2F, 0x57)
            VOICE_ROW(0x30, 0x58)
            VOICE_ROW(0x31, 0x59)
            VOICE_ROW(0x33, 0x5B)
            VOICE_ROW(0x34, 0x6A)
        case 0xE:
            if (isServant) {
                if (isEarly) {
                    PICK_VOICE(3, 0x48, 0x49, 0x4A);
                } else if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                    PICK_VOICE(3, 0x4B, 0x4C, 0xBE);
                } else {
                    PICK_VOICE(3, 0x4B, 0x4C, 0x4D);
                }
            } else {
                voice = VoiceAgainstFoe(unit);
            }
            break;
        case 0xF:
            if (isServant) {
                if (isEarly) {
                    if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                        PICK_VOICE(3, 0x4E, 0x4F, 0xBF);
                    } else {
                        PICK_VOICE(3, 0x4E, 0x4F, 0x50);
                    }
                } else {
                    PICK_VOICE(3, 0x51, 0x52, 0x53);
                }
            } else if (unit->actor->charaId == 0x67) {
                if (!g_UnitVoicesPlayed) {
                    int a[2];
                    a[0] = 0x57;
                    a[1] = 0x58;
                    count = 2;
                    int i = rng.Next() % count;
                    voice = a[i];
                    if (i == 0)
                        g_UnitVoicesPlayed |= 1;
                    else
                        g_UnitVoicesPlayed |= 2;
                } else if (!(g_UnitVoicesPlayed & 1)) {
                    voice = 0x57;
                    g_UnitVoicesPlayed |= 1;
                } else if (!(g_UnitVoicesPlayed & 2)) {
                    voice = 0x58;
                    g_UnitVoicesPlayed |= 2;
                }
            } else
                voice = 0x4E;
            break;
            VOICE_ROW(0x1D, unit->actor->charaId == 0x44 ? 0x9A : 0x60)
            VOICE_ROW(0x1E, unit->actor->charaId == 0x44 ? 0x9B : 0x61)
            VOICE_ROW(0x10, 0x54)
            VOICE_ROW(0x11, rng.Next() % 2 == 0 ? 0x55 : 0x56)
            VOICE_ROW(0x1F, unit->actor->charaId == 0x44 ? 0x9D : 0x63)
            VOICE_ROW(0x20, unit->actor->charaId == 0x44 ? 0x9C : 0x62)
        case 0x13:
            if (isServant) {
                if (isEarly) {
                    PICK_VOICE(4, 0x14, 0x17, 0x16, 0x19);
                } else {
                    PICK_VOICE(4, 0x15, 0x18, 0x16, 0x19);
                }
            } else
                voice = PickOfTwo(rng, 0x14, 0x15);
            break;
        case 0x14:
            if (isServant) {
                voice = isEarly ? 0x1A : 0x1B;
            } else {
                if (id == CHARA_ELIZABETH) {
                    voice = PickOfTwo(rng, 0x1A, 0xB5);
                    break;
                }
                voice = 0x1A;
            }
            break;
            VOICE_ROW(0x15, 0x20)
        case 0x16:
            if (isServant) {
                if (isEarly) {
                    PICK_VOICE(2, 0x1C, 0x1E);
                } else {
                    PICK_VOICE(2, 0x1D, 0x1F);
                }
            } else {
                if (id == CHARA_ELIZABETH_PARTNER) {
                    voice = PickOfTwo(rng, 0x1C, 0x1D);
                    break;
                }
                voice = 0x1C;
            }
            break;
        case 0x19:
            if (unit->kind == CHARA_ELIZABETH_PARTNER)
                voice = 0x40;
            else if (isEarly) {
                PICK_VOICE(2, 0x40, 0x42);
            } else if (unit->kind == CHARA_SABER && unit->master && unit->master->kind == 1) {
                PICK_VOICE(2, 0x41, 0x44);
            } else {
                PICK_VOICE(2, 0x41, 0x43);
            }
            break;
        case 0x1A:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                PICK_VOICE(4, 0xB6, 0xB7, 0xB8, 0xB9);
            } else if (isEarly) {
                PICK_VOICE(2, 0xB6, 0xB7);
            } else {
                PICK_VOICE(2, 0xB8, 0xB9);
            }
            break;
        case 0x1B:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                PICK_VOICE(2, 0xBA, 0xBB);
            } else
                voice = isEarly ? 0xBA : 0xBB;
            break;
        }
        if (voice != -1)
            result = CharaSound_PlayVoice(unit->kind, voice, 0, 0x7F);
    }
    return result;
}

#undef VOICE_ROW

#undef VOICE_ROW

inline void ScaleTo(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void DivideByHalf(Vec3WA &out, const Vec3WA &vec, int divisor)
{
    const Vec3WA *result = &vec;
    Vec3WA r;
    float half = (float)(divisor / 2);
    Vfpu_Vec3Scale(&r, result, 1.0f / half);
    Copy(out, r);
}

inline void MulByHalf(Vec3WA &out, const Vec3WA &vec, int factor)
{
    const Vec3WA *result = &vec;
    Vec3WA r;
    factor /= 2;
    Vfpu_Vec3Scale(&r, result, (float)factor);
    Copy(out, r);
}

inline void RotateAround(Vec3WA &out, const Vec3WA &pos, const Vec3WA &center, float angle, Vec3WA &away)
{
    Vec3WA *outPtr = &out;
    Sub(away, pos, center);
    Vec3_RotateY((Vec3 *)outPtr, (Vec3 *)&away, angle);
}

int BattleUnit_StepMove(BattleUnit *unit, int mode, int duration)
{
    Vec3WA moved, a, b, c, offset, turned, rotated;
    Vec3WA *movedPtr = &moved, *turnedPtr = &turned;
    if (duration < unit->moveTime)
        return 1;
    switch (mode) {
    case 0:
        Sub(c, unit->moveTarget, unit->moveStart);
        ScaleTo(b, c, (float)unit->moveTime);
        ScaleTo(a, b, 1.0f / (float)duration);
        Add(moved, unit->moveStart, a);
        unit->position = moved;
        break;
    case 1:
        Sub(a, unit->moveTarget, unit->moveStart);
        MulByHalf(b, a, (duration + duration - unit->moveTime + 1) * unit->moveTime);
        DivideByHalf(c, b, (duration + 1) * duration);
        Add(moved, unit->moveStart, c);
        unit->position = moved;
        break;
    case 2:
        Sub(a, unit->moveTarget, unit->moveStart);
        MulByHalf(b, a, (unit->moveTime - 1) * unit->moveTime);
        DivideByHalf(c, b, (duration - 1) * duration);
        Add(moved, unit->moveStart, c);
        unit->position = moved;
        break;
    case 3:
    case 4:
        float turn = 20.0f / (float)duration * 0.01745329252f;
        if (mode == 3)
            turn = -turn;
        RotateAround(rotated, unit->position, unit->moveTarget, turn, offset);
        Add(turned, rotated, unit->moveTarget);
        unit->position = turned;
        break;
    }
    int moveTime = unit->moveTime;
    int r = moveTime >= duration;
    unit->moveTime = moveTime + 1;
    return r;
}

int BattleUnit_IsServant(BattleUnit *unit)
{
    if (!unit) {
        return 0;
    }
    int type = Chara_GetKind(unit->actor);
    int kind = unit->kind;
    unsigned char result = 0;
    if (type == 1 && !CharaId_IsSilentServant(kind)) {
        result = 1;
    }
    return result & 0xFF;
}

int BattleUnit_IsAlive(BattleUnit *unit)
{
    int isAlive = 0;
    if (unit != 0) {
        int hp = Chara_GetHp(unit->actor);
        isAlive = (0 < hp);
    }
    return isAlive;
}

int BattleUnit_GetCharaKind(BattleUnit *unit)
{
    if (!(((int)unit->actor) != 0)) {
        return -1;
    }
    int result = Chara_GetKind(unit->actor);
    return result;
}

int BattleUnit_GetCharaId(BattleUnit *unit)
{
    return unit->charaId;
}

void BattleUnit_UpdateTurn(BattleUnit *state)
{
    if (state->turnMode == 0 || state->turnMode == 1) {
        Vec3WA target;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        if (BattleUnit_GetTurnTargetPos(state, state->turnTarget, &target)) {
            Vec3WA direction, delta;
            Vec3WA origin, difference;
            Vec3WA *input = &origin;
            state->GetPosition(&origin);
            Vfpu_Vec3Sub(&difference, &target, input);
            delta.x = difference.x;
            delta.y = difference.y;
            delta.z = difference.z;
            Vec3_NormalizeXZ((const Vec3 *)&delta, (Vec3 *)&direction);
            state->rotation.y = Vec3_GetYaw((Vec3 *)&direction);
        }
        if (!state->turnMode)
            state->turnTarget = 0;
    } else {
        state->rotation.y += state->turnStep;
        if (--state->moveLength <= 0) {
            if (state->turnMode == 2) {
                state->turnMode = 0;
                state->turnTarget = 0;
            } else if (state->turnMode == 3) {
                state->turnMode = 1;
            }
        }
    }
}

inline void AddTo(int &total, int amount)
{
    total += amount;
}

inline bool HasEffect18(BattleUnit *unit, int f)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasEffectBit((const int (*)[3])(&unit->effects), i, f))
            n++;
    return n > 0;
}

struct ActionBytes {
    unsigned char v[0x44];
};

inline int SetPos(int v)
{
    int r = -1;
    if (v > 0)
        r = v;
    return r;
}

extern "C" {
extern void BattleUnit_ApplySupport(BattleUnit *unit, BattleUnit *battle, HitEffectParams r, Action action)
{
    unsigned int kv2801 = 1u;
    if (r.applies) {
        Actor *x = unit->actor, *y = battle->actor;
        action.resistance = BattleUnit_GetMagicDefenseMod(battle);
        action.defense = BattleUnit_GetDamageCut(battle);
        int aid = -1;
        unsigned char ok = Action_Apply(x, y, &action, &aid);
        if (BattleUnit_ApplyCure(battle, aid, action.effects[5])) {
            int side = 0;
            if (battle->side == 0 || battle->side == 2)
                side = 1;
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, 0x4000);
        }
        if (battle->hitFlags)
            action.recovery = 1;
        if (r.addsEffect) {
            int zkd = action.effects[0];
            if (BattleUnit_TryAddEffect(battle, zkd, action.effects[1], action.effects[2], action.effects[3],
                    action.effects[4], action.effects[5], unit->side, kv2801) &&
                zkd == 9 && BattleUnit_IsServant(unit->servant))
                BattleUnit_PlayVoice(unit->servant, 0x16, 0);
            if (aid == 0xB) {
                int side = 0;
                if (battle->side == 0 || battle->side == 2)
                    side = 1;
                Battle *bt = Battle_Get();
                if (bt)
                    BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, unit->hitFlags);
            }
        }
        if (!ok)
            r.action = -1;
        else if (!((ActionBytes *)&action)->v[0x20] && HasEffect18(battle, 0x18))
            action.hp = 0;
        if (aid == 0x22) {
            unit->damageTotal += action.mp;
            unit->hitFlags |= HIT_MP_DAMAGE;
        } else
            unit->damageTotal += action.hp;
        if (!((ActionBytes *)&action)->v[0x20])
            AddTo(unit->turnDamage, action.hp);
        if (((ActionBytes *)&action)->v[0x20]) {
            int d = SetPos(action.hp), e = SetPos(action.mp);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, d, e, 0xC, 0, 0, battle->hitFlags);
            battle->hitCount = 0;
            battle->damageTotal = 0;
            battle->hitFlags = 0;
            if (d > 0)
                BattleUnit_RefreshIdle(battle);
        } else if (ok && action.source.kind == ACTION_SOURCE_SKILL && HasEffect18(battle, 0x16)) {
            int v = Skill_GetMpCost(action.source.skill, unit->actor, 1);
            Chara_AddMp(battle->actor, v);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, -1, v, 0xC, 0, 0, 0);
            r.action = 8;
            BattleUnit_PlayHitEffect(battle);
            unit->hitFlags |= HIT_SHIELDED;
        }
        int k = unit->side;
        if ((k == 2 && battle->side == 0) || (k == 3 && battle->side == 1)) {
            if (BattleUnit_IsServant(battle))
                BattleUnit_PlayVoice(battle, 0x14, 0);
        }
    }
    BattleUnit_StartHitEffect(battle, r);
}
}

inline void PlayVoice(int id, int channel, unsigned char loops, int fade, int volume)
{
    Sound_PlayVoice(g_Sound, id, channel, loops, fade, volume);
}

inline int NameOf(BattleUnit *unit)
{
    return (int)Chara_GetName(*(int *)((char *)unit + 0x18));
}

void BattleUnit_RequestHougu(BattleUnit *unit)
{
    char path[0x100];
    BattleUnit_ReleaseHougu(unit);
    int n = -1;
    if (((int)unit->actor))
        n = Actor_GetVariant(unit->actor);
    if (n < 0) {
        if (unit->kind == CHARA_CASTER_3)
            sprintf(path, s_pack_btl_s_1d_hougu, Chara_GetName(0x13), 1);
        else if (unit->kind == CHARA_ARCHER_3)
            sprintf(path, s_pack_btl_s_1d_hougu, Chara_GetName(0x12), 1);
        else {
            sprintf(path, s_pack_btl_s_hougu, NameOf(unit), n);
        }
    } else {
        sprintf(path, s_pack_btl_s_1d_hougu, NameOf(unit), n);
    }
    LoadScreen_SetMode(0);
    Pak_Request(path, 0x200, -1, 0, 0);
    unit->active = 0;
    if (unit->kind == CHARA_SABER)
        PlayVoice(0x33, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3)
        PlayVoice(0x32, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_CASTER || unit->kind == CHARA_CASTER_3)
        PlayVoice(0x34, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_GILGAMESH)
        PlayVoice(0x25, 0, 0, 0, 0x7F);
}

void BattleUnit_ResetWeapons(BattleUnit *unit, int unused)
{
    BattleUnit *unitValue = unit;
    BattleUnit *unitValueValue = unitValue;
    int q_kind = unitValue->kind;
    if (q_kind == CHARA_ARCHER) {
        Actor_ShowWeapon(unitValue->actor, 0, 0);
        Actor_ShowWeapon(unitValueValue->actor, 1, 1);
        Actor_ShowWeapon(unitValueValue->actor, 2, 1);
        Actor_ShowWeapon(unitValueValue->actor, 3, 0);
        Actor_ShowWeapon(unitValueValue->actor, 4, 0);
        Actor_ShowWeapon(unitValueValue->actor, 5, 0);
        Actor_ShowWeapon(unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_GILGAMESH) {
        Actor_ShowWeapon(unitValue->actor, 0, 0);
        Actor_ShowWeapon(unitValueValue->actor, 1, 0);
        Actor_ShowWeapon(unitValueValue->actor, 2, 0);
        Actor_ShowWeapon(unitValueValue->actor, 3, 0);
        Actor_ShowWeapon(unitValueValue->actor, 4, 0);
        Actor_ShowWeapon(unitValueValue->actor, 5, 0);
        Actor_ShowWeapon(unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_KARNA) {
        Actor_ShowWeapon(unitValue->actor, 2, 0);
    } else if (q_kind == 22) {
        Actor_ShowWeapon(unitValue->actor, 0, 1);
        Actor_ShowWeapon(unitValueValue->actor, 1, 1);
        Actor_ShowWeapon(unitValueValue->actor, 2, 0);
    } else if (Chara_GetKind(unitValue->actor) == 1) {
        Actor_ShowWeapon(unitValueValue->actor, 0, 1);
        Actor_ShowWeapon(unitValueValue->actor, 1, 1);
        Actor_ShowWeapon(unitValueValue->actor, 2, 1);
    }
    Actor_SetHands(unitValueValue->actor, 0, 1, 0);
    Actor_SetHands(unitValueValue->actor, 1, 1, 0);
    if (Chara_GetKind(unitValueValue->actor) != 2) {
        int enable = 0;
        if (unitValueValue->kind != 22 && unitValueValue->kind != 8)
            enable = 1;
        if ((unsigned char)enable)
            Actor_SelectFace(unitValueValue->actor, 1);
    }
}

struct ListMem {};

inline void *NewNode(const ListMem &, int size)
{
    return Mem_New(size);
}

template <class T> inline void InitList(List<T> *list, const ListMem &)
{
    list->head = 0;
    int size = sizeof(TNode<T>);
    TNode<T> *node = (TNode<T> *)NewNode(ListMem(), size);
    node->next = node;
    node->prev = node;
    list->head = node;
}

template <class T> inline void InitList(List<T> *list)
{
    InitList(list, ListMem());
}

inline void ClearVec(Vec3WA *result)
{
    Vec3WA zero;
    zero.x = zero.y = zero.z = 0.0f;
    *result = zero;
}

BattleUnit *BattleUnit_Ctor(BattleUnit *unit, int arg)
{
    unit->actor = 0;
    unit->foe = 0;
    unit->master = 0;
    unit->servant = 0;
    unit->prop = 0;
    unit->params.preview = 0;
    unit->params.id = -1;
    unit->params.crit = 0;
    unit->params.hp = unit->params.mp = 0;
    unit->params.reduction = 0;
    unit->params.magicAttackMod = unit->params.magicDefenseMod = 0.0f;
    unit->params.attackMod = unit->params.defenseMod = unit->params.critMod = unit->params.targetCritMod = 0.0f;
    unit->params.damageCut = unit->params.startHp = 0;
    unit->params.multiplier = -1.0f;
    InitList(&unit->pendingEntries);
    unit->hitSource = unit->hitDamage = 0;
    unit->hitAction = -1;
    unit->hitSound = unit->hitBone = unit->hitEffect = -1;
    unit->hitCmdKind = 0;
    unit->script = (Script *)(unit->hitExtra = 0);
    unit->houguCond1 = unit->houguJoin1 = unit->houguCond2 = unit->houguJoin2 = unit->houguCond3 = unit->houguValue1 =
        unit->houguValue2 = unit->houguValue3 = 0;
    InitList(&unit->patterns);
    InitList(&unit->shotEvents);
    InitList(&unit->shakeEvents);
    InitList(&unit->showEvents);
    InitList(&unit->freezeEvents);
    InitList(&unit->slowEvents);
    InitList(&unit->effectEvents);
    InitList(&unit->rollEvents);
    InitList(&unit->fovEvents);
    InitList(&unit->nearEvents);
    InitList(&unit->farEvents);
    InitList(&unit->handEvents);
    InitList(&unit->weaponEvents);
    InitList(&unit->faceEvents);
    InitList(&unit->blinkEvents);
    InitList(&unit->damageNumberEvents);
    InitList(&unit->fieldEvents);
    InitList(&unit->screenFadeEvents);
    InitList(&unit->holdEvents);
    InitList(&unit->fieldFadeEvents);
    InitList(&unit->fadeEvents);
    InitList(&unit->actionVoiceEvents);
    InitList(&unit->moveEvents);
    InitList(&unit->zoomEvents);
    InitList(&unit->shiftEvents);
    InitList(&unit->bloomEvents);
    InitList(&unit->textEvents);
    InitList(&unit->propShowEvents);
    unit->chainRateBonus = 0;
    InitList(&unit->messages);
    Vec3WA *skillHitPosition = &unit->skillHitPosition;
    unit->skillHitSound = unit->skillHitBone = unit->skillHitEffect = unit->skillHitAddsEffect = unit->skillHitAction =
        -1;
    unit->skillHitFrame = -1;
    unit->skillHitSource = 0;
    ClearVec(skillHitPosition);
    unit->skillHitApplies = 1;
    unit->skillHitMode = 0;
    unit->support.source.kind = -1;
    unit->support.source.category = unit->support.source.item = unit->support.source.skill = -1;
    unit->support.preview = 0;
    unit->support.hp = unit->support.mp = 0;
    unit->support.recovery = unit->support.reduction = 0;
    unit->support.defense = 0;
    unit->support.effects[0] = unit->support.effects[1] = unit->support.effects[2] = unit->support.effects[3] =
        unit->support.effects[4] = unit->support.effects[5] = 0;
    unit->support.resistance = 0.0f;
    unit->houguPack = 0;
    Layout_Init((Layout *)unit->layout);
    unit->downed = 0;
    InitList(&unit->files);
    InitList(&unit->effectHandles);
    unit->fieldLink = 0;
    unit->patternIndex = -1;
    BattleUnit_Reset(unit, arg);
    return unit;
}

struct Base {
    char p0[0x3F0];
    int model;
    char p3F4[0x140];
    unsigned char alpha;
    char p535[0x16CF];
    virtual void Tick();
};

struct __attribute__((aligned(16))) V4 {
    float x, y, z, w;

    V4() {}

    V4(float f) : x(f), y(f), z(f), w(f) {}
};

inline float Lerp(const float &a, const float &b, const float &t)
{
    return a + (b - a) * t;
}

inline int IsUndying(Battle *battle, int i)
{
    unsigned char *undying = battle->undying;
    undying += i;
    return *undying;
}

void BattleUnit_Update(BattleUnit *unit)
{
    int isHeld = 0;
    if (unit->held > 0) {
        unit->held--;
        isHeld = 1;
    } else if (unit->held < 0)
        isHeld = 1;
    if (unit->actor && !isHeld) {
        BattleUnit_UpdateIdleMotion(unit);
        BattleUnit_UpdateTransform(unit);
        ((Base *)unit->actor)->Tick();
        BattleUnit_UpdateEffects(unit);
        unit->frame++;
    }
    if (unit->fadeFlags) {
        Battle *battle = Battle_Get();
        if (!battle || !IsUndying(battle, unit->side)) {
            float alpha = 1.0f;
            if (unit->fadeFrames == 0) {
                if (unit->fadeFlags & UNIT_FADES_IN) {
                    Model *model = &unit->actor->model;
                    model->alpha = 0xFF;
                    model->flags |= MODEL_ALPHA_SET;
                } else if (unit->fadeFlags & UNIT_FADES_OUT) {
                    Model *model = &unit->actor->model;
                    model->alpha = 0;
                    model->flags |= MODEL_ALPHA_SET;
                }
                unit->fadeFlags = 0;
            } else {
                float progress = (float)unit->fadeFrame / (float)unit->fadeFrames;
                if (unit->fadeFlags & UNIT_FADES_IN)
                    alpha = Lerp(0.0f, 1.0f, progress);
                else if (unit->fadeFlags & UNIT_FADES_OUT)
                    alpha = Lerp(1.0f, 0.0f, progress);
                switch (unit->fadeKind) {
                case 0:
                    Model *model = &unit->actor->model;
                    model->alpha = (int)(alpha * 255.0f);
                    model->flags |= MODEL_ALPHA_SET;
                    break;
                case 1:
                    unsigned char materialAlpha = (int)(alpha * 255.0f);
                    switch (unit->kind) {
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                        Model_SetMaterialAlphaByName(&unit->actor->model, (int)s_e_shi_M, materialAlpha);
                        Model_SetMaterialAlphaByName(&unit->actor->model, (int)s_e_shi_M_IES_CULL_NONE, materialAlpha);
                    }
                    break;
                }
                unit->fadeFrame++;
                if (unit->fadeFrames < unit->fadeFrame)
                    unit->fadeFlags = 0;
            }
        }
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && unit->state == 0x1F)
        Layout_Update((Layout *)unit->layout);
    if (unit->kind == CHARA_ARCHER && unit->state == 0x1C) {
        if (unit->frame == 0x89 || unit->frame == 0x8B || unit->frame == 0x8D) {
            if (Battle_IsSkillClashFor(unit->side, 0) || Battle_IsExtraAttackFor(unit->side))
                BattleUnit_CreateEffect(unit, 0x1002000, 0x19, -1, 0, 0);
        }
        if (unit->frame == 0x88 && Battle_IsSkillClashFor(unit->side, 1))
            BattleUnit_Show(unit, 1, 0, 0);
    }
    if (unit->prop) {
        BattleProp_Update((BattleProp *)unit->prop);
        if (unit->kind == CHARA_KIARA) {
            Mat4A m;
            Model_GetWorldMatrixById(&unit->actor->model, 0x3E7, &m);
            Mat4A o;
            Mat4_Set(&o, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10],
                m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
            V4 v(10.0f);
            Mat4A q;
            Vfpu_Mat4Identity(&q);
            q.m[0] = v.x;
            q.m[5] = v.y;
            q.m[10] = v.z;
            Vfpu_Mat4Mul(&o, &m, &q);
            BattleProp_SetMatrix(unit->prop, &o);
        }
    }
}

template <class T> inline T *GetHead(T *const &head)
{
    if (head)
        return head;
    return 0;
}

template <void (*Clear)(ListHead *), class T> inline void DestroyList(List<T> *list)
{
    if (list) {
        Clear((ListHead *)list);
        if (list->head)
            Mem_Free(GetHead(list->head));
    }
}

void BattleUnit_Dtor(BattleUnit *unit, int f)
{
    if (!unit)
        return;
    BattleUnit_Release(unit);
    DestroyList<List_ClearNoFail_0899FEF8>(&unit->effectHandles);
    DestroyList<List_ClearNoFail_0899FE98>(&unit->files);
    Layout_Delete((Layout *)unit->layout, 2);
    DestroyList<List_ClearNoFail_0899FA78>(&unit->messages);
    DestroyList<List_ClearNoFail_0899FA18>(&unit->propShowEvents);
    DestroyList<List_ClearNoFail_0899F9B8>(&unit->textEvents);
    DestroyList<List_ClearNoFail_0899F958>(&unit->bloomEvents);
    DestroyList<List_ClearNoFail_0899F8F8>(&unit->shiftEvents);
    DestroyList<List_ClearNoFail_0899F898>(&unit->zoomEvents);
    DestroyList<List_ClearNoFail_0899F838>(&unit->moveEvents);
    DestroyList<List_ClearNoFail_0899F7D8>(&unit->actionVoiceEvents);
    DestroyList<List_ClearNoFail_0899F778>(&unit->fadeEvents);
    DestroyList<List_ClearNoFail_0899F718>(&unit->fieldFadeEvents);
    DestroyList<List_ClearNoFail_0899F6B8>(&unit->holdEvents);
    DestroyList<List_ClearNoFail_0899F658>(&unit->screenFadeEvents);
    DestroyList<List_ClearNoFail_0899F5F8>(&unit->fieldEvents);
    DestroyList<List_ClearNoFail_0899F598>(&unit->damageNumberEvents);
    DestroyList<List_ClearNoFail_0899F538>(&unit->blinkEvents);
    DestroyList<List_ClearNoFail_0899F4D8>(&unit->faceEvents);
    DestroyList<List_ClearNoFail_0899F478>(&unit->weaponEvents);
    DestroyList<List_ClearNoFail_0899F418>(&unit->handEvents);
    DestroyList<List_ClearNoFail_0899F3B8>(&unit->farEvents);
    DestroyList<List_ClearNoFail_0899F358>(&unit->nearEvents);
    DestroyList<List_ClearNoFail_0899F2F8>(&unit->fovEvents);
    DestroyList<List_ClearNoFail_0899F298>(&unit->rollEvents);
    DestroyList<List_ClearNoFail_0899F238>(&unit->effectEvents);
    DestroyList<List_ClearNoFail_0899F1D8>(&unit->slowEvents);
    DestroyList<List_ClearNoFail_0899F178>(&unit->freezeEvents);
    DestroyList<List_ClearNoFail_0899F118>(&unit->showEvents);
    DestroyList<List_ClearNoFail_0899F0B8>(&unit->shakeEvents);
    DestroyList<List_ClearNoFail_0899F058>(&unit->shotEvents);
    if (&unit->infoRank)
        DestroyList<List_ClearNoFail_0899FE38>(&unit->patterns);
    DestroyList<List_ClearNoFail_0899EFF8>(&unit->pendingEntries);
    if (f & 1)
        delete unit;
}

void BattleUnit_Release(BattleUnit *unit)
{
    BattleUnit_ReleaseHougu(unit);
    BattleUnit_FreeCamBank(unit);
    BattleUnit_DeleteAllEffects(unit);
    List<BattleFilePtr>::iterator it;
    it = unit->files.begin();
    while (it != unit->files.end()) {
        struct BattleFile *file = *it;
        EffectSystem_RemovePack((int)file);
        File_Free(file);
        it = unit->files.erase(it);
    }
    List_ClearNoFail_0899FE98((ListHead *)&unit->files);
    Actor_ShowWeapon(unit->actor, 0, 0);
    Actor_ShowWeapon(unit->actor, 1, 0);
    Actor_ShowWeapon(unit->actor, 2, 0);
    Actor_ShowWeapon(unit->actor, 3, 0);
    Actor_ShowWeapon(unit->actor, 4, 0);
    Actor_ShowWeapon(unit->actor, 5, 0);
    Actor_ShowWeapon(unit->actor, 6, 0);
    if (unit->script) {
        Script_Dtor((Script *)unit->script, 3);
        unit->script = 0;
    }
    BattleUnit_DeleteProp(unit);
    if (unit->prop) {
        BattleProp_Dtor((void *)unit->prop, 3);
        unit->prop = 0;
    }
    Chara_ReleaseMotion(unit->actor);
    if (unit->actor->skillTable) {
        Mem_Free(unit->actor->skillTable);
        unit->actor->skillTable = 0;
    }
    Chara_ReleaseResources(unit->actor, 0);
    unit->actor = 0;
}

struct Hd {
    int a, b, c, d, e, f, g, h, i;
};

struct Sc : Script {
    Sc() { Script_Init(this); }

    void *operator new(unsigned int n) { return Mem_New(n); }
};

struct Bg {
    char pad0[0x104];
    float f104[3];
};

inline void SetPatternHeader(BattleUnit *unit, const Hd *header)
{
    unit->infoRank = header->a;
    unit->houguCond1 = header->b;
    unit->houguJoin1 = header->c;
    unit->houguCond2 = header->d;
    unit->houguJoin2 = header->e;
    unit->houguCond3 = header->f;
    unit->houguValue1 = header->g;
    unit->houguValue2 = header->h;
    unit->houguValue3 = header->i;
}

inline void PoisonForever(BattleUnit *unit, int bit, int value)
{
    int side = unit->side;
    int ailmentStacks = unit->ailmentStacks;
    BattleUnit_ClearAilment(unit);
    unit->ailmentStacks = ailmentStacks;
    unit->ailmentFlags |= bit;
    unit->ailmentKind = 3;
    unit->ailmentTurns = -1;
    unit->ailmentValue = value;
    unit->ailmentSource = side;
}

inline const int &ByValue(const int &x)
{
    return x;
}

static inline void AddTrapAilment(BattleUnit *unit, Battle *battle)
{
    if (battle) {
        float *powers = 0;
        Bg *field = (Bg *)BgField_Get();
        if (field)
            powers = field->f104;
        if (powers) {
            int poison = (int)powers[0], stun = (int)powers[1], weaken = (int)powers[2];
            if (battle->flags & BATTLE_POISON_TRAP_ON) {
                if (unit->side == 0)
                    PoisonForever(unit, AILMENT_POISON, poison);
            } else if (battle->flags & BATTLE_STUN_TRAP_ON) {
                if (unit->side == 0)
                    PoisonForever(unit, AILMENT_PARALYSIS, stun);
            } else if (battle->flags & BATTLE_ZONE_TRAP_ON) {
                if (unit->side == 0 || unit->side == 1)
                    PoisonForever(unit, AILMENT_WEAKENS_ATTACK, weaken);
            }
        }
    }
}

static inline void LoadCamerasAndLowerFloaters(BattleUnit *unit)
{
    Chara_LoadCamBank(unit);
    {
        int kind = unit->kind;
        if (kind == 0x39 || kind == 0x3A || kind == 0x3B || kind == 0x3C || kind == 0x3D) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (kind == 0x43 || kind == 0x44 || kind == 0x45 || kind == 0x46 || kind == 0x47) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (kind == 0x4D || kind == 0x4E || kind == 0x4F || kind == 0x50 || kind == 0x51) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (kind == 0x35) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        }
    }
}

static inline void ReadUnitPattern(int *words, UnitPattern &pattern)
{
    pattern.f0 = words[0];
    pattern.f4 = words[1];
    pattern.f8 = words[2];
    pattern.commands[0] = words[3];
    pattern.rates[0] = words[4];
    pattern.commands[1] = words[5];
    pattern.rates[1] = words[6];
    pattern.commands[2] = words[7];
    pattern.rates[2] = words[8];
    pattern.commands[3] = words[9];
    pattern.rates[3] = words[10];
    pattern.commands[4] = words[11];
    pattern.rates[4] = words[12];
    pattern.commands[5] = words[13];
    pattern.rates[5] = words[14];
    pattern.cond.a = words[15];
    pattern.cond.b = words[16];
    pattern.cond.c = words[17];
    pattern.cond.d = words[18];
    pattern.cond.e = words[19];
    pattern.cond.f = words[20];
    pattern.cond.g = words[21];
    pattern.cond.h = words[22];
    pattern.weight = words[23];
    pattern.priority = words[24];
}

void BattleUnit_Load(BattleUnit *unit, int id, int charaId, int params, int mode, int costume, int variant)
{
    unit->kind = id;
    unit->charaId = charaId;
    int charaKind;
    if (unit->side == 0)
        charaKind = 0;
    else if (unit->side == 1)
        charaKind = 2;
    else if (unit->side == 2)
        charaKind = 1;
    else if (unit->side == 3)
        charaKind = 3;
    else
        charaKind = 4;
    Actor *actor = Chara_LoadModel(0, charaKind, ByValue(unit->kind), -1, ByValue(unit->charaId), 0, params, mode, 0,
        costume, variant, 0, 0, 0, 0);
    if (actor) {
        unit->actor = actor;
        Chara_LoadAtk((AttackOwner *)actor);
        Chara_LoadMotion(unit->actor);
        if (unit->side < 2)
            unit->role = unit->kind < 0x2F ? 1 : 3;
        else if (unit->side < 4)
            unit->role = 2;
        unit->baseId = Chara_GetBaseId(unit->actor);
        unit->visible = unit->role != 2;
        unit->script = new Sc;
        char path[0x100];
        sprintf(path, s_battle_Script_chr_s_chrAct_dat, Chara_GetName(CharaId_GetBase(unit->kind)));
        Script_LoadFile(unit->script, path);
        unit->script->pc = (int *)unit->script->file;
        unit->script->varCount = 2;
        unit->script->vars = (int *)Mem_NewArray(unit->script->varCount * 4);
        unit->script->vars[0] = unit->side;
        unit->actions = (int *)(unit->script->base + ((int *)unit->script->base)[2]);
        unit->actionTimes = (int)(unit->script->base + ((int *)unit->script->base)[3]);
        unit->skills = (int *)(unit->script->base + ((int *)unit->script->base)[4]);
        unit->items = (int *)(unit->script->base + ((int *)unit->script->base)[5]);
        unit->script->subCount = 2;
        unit->script->subs = (Script *)__vec_new(0, unit->script->subCount, 0xE0, Script_Init);
        for (int i = 0; i < unit->script->subCount; i++) {
            unit->script->subs[i].owner = unit->script;
            unit->script->subs[i].base = unit->script->base;
        }
        BattleUnit_StartAction(unit, 0);
        Script_Update(unit->script, 1);
        if (Chara_GetKind(unit->actor) == 1 || Chara_GetKind(unit->actor) == 2) {
            int section = CharaId_GetResourceIndex(unit->charaId) + 6;
            int *cursor = ((int *)unit->script->base);
            cursor = (int *)((char *)cursor + cursor[section]);
            if (cursor) {
                const int *header = cursor;
                cursor += 9;
                SetPatternHeader(unit, (Hd *)header);
                while (*cursor != -1) {
                    UnitPattern pattern;
                    ReadUnitPattern(cursor, pattern);
                    unit->patterns.push_back(pattern);
                    cursor += 25;
                }
            }
        }
        BattleUnit_SetTurnTarget(unit, 1, 1);
        if (unit->side == 1)
            BattleUnit_InitHp(unit);
        BattleUnit_InitMp(unit);
        BattleUnit_ResetWeapons(unit, 0);
        List_ClearNoFail_0899FE98((ListHead *)&unit->files);
        {
            char effectPath[0x100];
            sprintf(effectPath, s_effect_battle_eb_s_efp, Chara_GetName(unit->kind));
            BattleFilePtr file = (BattleFilePtr)File_Load(effectPath, 0, 0, -1, 0, 0);
            unit->files.push_back(file);
            EffectSystem_AddPack((int)file, 0, 0);
        }
        LoadCamerasAndLowerFloaters(unit);
        Battle *battle = Battle_Get();
        AddTrapAilment(unit, battle);
        if (unit->kind == CHARA_KIARA) {
            unit->propVisible = 1;
            BattleUnit_LoadProp(unit, (int)s_chr_kia_kia_skull_psp_Im, (int)s_chr_kia_kia_skull_mob, 0.1f);
            BattleProp_LoadUvAnim((BattleProp *)unit->prop, (int)s_chr_kia_kia_skull_Imta);
            BattleProp_PlayMotion((BattleProp *)unit->prop, 0, 1);
            BattleUnit_CreateEffect(unit, 0x335200F, 999, -1, 4, 0x100);
        }
        if (variant == 2 && unit->kind == CHARA_ROBIN)
            Chara_SetDeathTextures(actor->textures, 1);
    }
}
