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

void *BattleUnit_GetMasterOrServant(BattleUnit *unit, int i)
{
    int k = (int)unit->actor;
    void *r = 0;
    switch (i) {
    case 0:
        if (!Chara_GetKind((Actor *)k))
            r = unit;
        else
            r = unit->master;
        break;
    case 1:
        if (!Chara_GetKind((Actor *)k))
            r = unit->servant;
        else
            r = unit;
        break;
    }
    return r;
}

void BattleUnit_DrawShadow(int p0)
{
    if (p0 == 0) {
        return;
    }
    Actor_DrawBlobShadow((Actor *)p0, 1, 0.0f);
}

int BattleUnit_HasShadow(int arg0, int arg1)
{
    if ((arg0 != 0x1F) || (arg1 == 0)) {
        return 1;
    }
    return 0;
}

int BattleUnit_UpdateHouguLoad(BattleUnit *unit)
{
    char buf[0x100];
    if (unit->active)
        return Sound_GetAt3State(1) != 1;
    if (!Pak_PendingCount()) {
        BattleEffect_LoadHouguFields();
        int n = -1;
        if (unit->actor)
            n = Actor_GetVariant((unit->actor));
        int id = unit->GetKind();
        if (unit->kind == CHARA_CASTER_3) {
            id = 0x13;
            n = 1;
        } else if (unit->kind == CHARA_ARCHER_3) {
            id = 0x12;
            n = 1;
        }
        if (n < 0)
            sprintf(buf, s_chr_s_0004_mob, Chara_GetName(id));
        else
            sprintf(buf, s_chr_s_0004_1d_mob, Chara_GetName(id), n);
        int h = (int)MotionPak_Load(buf, 0);
        MotionSet_SetPak((unit->actor->motionSet), 3, h);
        sprintf(buf, s_effect_battle_eb_sp_s_efp, Chara_GetName(id));
        void *p = (void *)(unit->houguPack = (int)ObjFile_FindDataByName(buf, 0, 0));
        if (p)
            EffectSystem_AddPack((int)p, 0, 0);
        if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) {
            sprintf(buf, s_battle_interface_s_hougu_dat, Chara_GetName(id));
            LayoutRes_Load(buf, 0x7D9, (int)1);
            sprintf(buf, s_battle_interface_s_hougu_mob, Chara_GetName(id));
            ResTable_Add(buf, 0x7D1);
            sprintf(buf, s_battle_interface_s_0001_txb, Chara_GetName(id));
            TexBank_Load(buf, 0x1F7, 0);
            Layout_Setup((Layout *)(unit->layout), 0x7D9, 0x7D1, 0x1F7, 1, 1);
        }
        int k = CharaId_GetHouguMotion(unit->kind);
        if (k == -1)
            return 1;
        BattleUnit_PlayVoice(unit, k, 0);
        unit->active = 1;
    }
    return 0;
}

void BattleUnit_ReleaseHougu(BattleUnit *unit)
{
    if (unit->actor->motionSet->paks[3]) {
        MotionPak_Release((MotionPak *)(unit->actor->motionSet->paks[3]));
        MotionSet_SetPak((unit->actor->motionSet), 3, 0);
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
    if (!(((int)unit->script) == 0)) {
        Script_Update((Script *)((int)unit->script), 1);
    }
    BattleUnit_ApplyFieldTint(unit);
}

void BattleUnit_GetForward(BattleUnit *battleUnit, Vec3 *out)
{
    BattleUnit **pp = (BattleUnit **)battleUnit;
    Mat4 m = (*(Mat4 *)&(*pp)->effectIds[4][11]);
    float x = m.m[8], y = m.m[9], z = m.m[10];
    out->x = x;
    out->y = y;
    out->z = z;
}

void BattleUnit_SetFoe(BattleUnit *unit, int param_2)
{
    int iVar1;
    unsigned int uVar2;
    unsigned char new_var;
    iVar1 = (int)Battle_Get();
    if (iVar1 != 0) {
        if ((param_2 < 0) || (param_2 > 3)) {
            uVar2 = 0;
        } else {
            new_var = 0xf4;
            uVar2 = *((unsigned int *)((iVar1 + new_var) + (param_2 * 4)));
        }
        unit->foe = (BattleUnit *)uVar2;
    }
}

void BattleUnit_SetMaster(BattleUnit *unit, int param_2)
{
    int iVar1;
    int new_var;
    unsigned int uVar2;
    iVar1 = (int)Battle_Get();
    if (iVar1 != 0) {
        if ((param_2 < 0) || ((3 + 1) <= param_2)) {
            uVar2 = 0;
        } else {
            new_var = iVar1 + 0xf4;
            uVar2 = *((unsigned int *)(new_var + (param_2 * 4)));
        }
        unit->master = (BattleUnit *)uVar2;
    }
}

void BattleUnit_SetServant(BattleUnit *unit, int param_2)
{
    int iVar1;
    int new_var;
    unsigned int uVar2;
    iVar1 = (int)Battle_Get();
    if (iVar1 != 0) {
        if ((param_2 < 0) || ((3 + 1) <= param_2)) {
            uVar2 = 0;
        } else {
            new_var = iVar1 + 0xf4;
            uVar2 = *((unsigned int *)(new_var + (param_2 * 4)));
        }
        unit->servant = (BattleUnit *)uVar2;
    }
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
        BattleUnit_DeleteProp((unit));
        return 0;
    }
    if (!BattleProp_LoadMotions((BattleProp *)(unit->prop), (const char *)motionFile)) {
        BattleUnit_DeleteProp((unit));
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

int BattleUnit_LoadProp(BattleUnit *state, int first, int second, float speed)
{
    if (!(first | second)) {
        return 0;
    }

    Data *data = new Data;
    state->prop = (int)data;
    if (!data) {
        return 0;
    }
    if (!BattleProp_LoadModel((BattleProp *)data, first, speed)) {
        BattleUnit_DeleteProp((state));
        return 0;
    }
    if (second && !BattleProp_LoadMotions((BattleProp *)(state->prop), (const char *)second)) {
        BattleUnit_DeleteProp((state));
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

void BattleUnit_StartFadeOnDeath(BattleUnit *battleUnit, unsigned char on, int v)
{
    int new_var;
    int new_var2;
    if (on) {
        ((F *)battleUnit)->f |= 1;
    } else {
        new_var2 = 2;
        ((F *)battleUnit)->f |= new_var2;
    }
    new_var = ((F *)battleUnit)->f;
    ((F *)battleUnit)->f = new_var;
    ((F *)battleUnit)->h = v;
    ((F *)battleUnit)->g = 0;
    ((F *)battleUnit)->i = 1;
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
    int flip = BattleMotion_IsLoop(id);
    int prev = unit->motionId;
    int show;
    struct A *a;
    if (mode > 0)
        flip = mode != 1;
    show = (prev == 0x3EA) | (id == 0x3EA);
    if (prev == 0x3EA && (id == 0x3F3 || id == 0x3F2))
        show = 0;
    if (prev == 0x640 || id == 0x640 || prev == 0x641 || id == 0x641)
        show = 0;
    if (prev == 0x514 || id == 0x514)
        show = 0;
    if (prev == 0x51E || id == 0x51E)
        show = 0;
    if (prev == 0x528 || id == 0x528)
        show = 0;
    if (prev == 0x532 || id == 0x532)
        show = 0;
    if (prev == 0x578 || id == 0x578)
        show = 0;
    if (prev == 0x582 || id == 0x582)
        show = 0;
    if (prev == 0x58C || id == 0x58C)
        show = 0;
    if (prev == 0x596 || id == 0x596)
        show = 0;
    if (prev == 0x5A0 || id == 0x5A0)
        show = 0;
    if (prev == 0x5AA || id == 0x5AA)
        show = 0;
    if (prev == 0x3F2)
        show = 0;
    a = (A *)unit->actor;
    if (a) {
        unit->motionId = id;
        if (flip)
            *a->model |= 1;
        else
            *a->model &= ~1;
        if (show)
            *a->model |= 4;
        else
            *a->model &= ~4;
        MotionSet_Play((int)a->model, -1, id, a->slot, 0, 0.0f);
    }
}

int BattleUnit_IsMotionDone(BattleUnit *unit)
{
    int done = 1;
    if (unit->actor)
        done = Model_IsMotionDone(&unit->actor->model);
    return done;
}

void BattleUnit_StartAction(BattleUnit *unit, int act)
{
    if (act == -1 || act == 0x29)
        return;
    unit->actionAtk = BattleUnit_GetAtkForAction(unit, act);
    Script_PrepareSub(((Script *)unit->script), ((const int *)unit->actions)[act]);
    Script_StopSub(((Script *)unit->script), 0);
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
    int effect = SkillData_Get28(id);
    if (effect != -1)
        BattleUnit_PlayVoice(unit, effect, 0);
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

inline int Busy1(char *a)
{
    return Model_IsMotionDone((Model *)(a + 0x3F0));
}

inline int Busy(BattleUnit *unit)
{
    return Busy1(((char *)unit->actor));
}

int BattleUnit_IsStateDone(BattleUnit *unit)
{
    int r = 1;
    switch (unit->state) {
    case 1:
        if (CharaId_HasAdvanceCam(unit->kind)) {
            int a = Busy(unit);
            int d = ((IsStateDoneCamera *)g_Camera)->Done();
            r = (a != 0) & (d != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            r = 0;
        break;
    case 2:
        if (CharaId_HasReturnCam(unit->kind)) {
            int a = Busy(unit);
            int d = ((IsStateDoneCamera *)g_Camera)->Done();
            r = (a != 0) & (d != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            r = 0;
        if (r) {
            BattleUnit_SetState(unit, 3, 0);
            r = 0;
        }
        break;
    default:
        if (unit->motionId == 0x76C) {
            if (Busy(unit)) {
                if (Battle_TestFlags(4)) {
                    BattleUnit_PlayMotion(unit, 0x4CE, 0);
                    r = 0;
                } else if (Battle_TestFlags(0x80)) {
                    BattleUnit_PlayMotion(unit, 0x4CF, 0);
                    r = 0;
                }
            } else
                r = 0;
        } else
            r = Busy(unit);
        break;
    }
    return r;
}

int BattleUnit_IsDead(BattleUnit *unit)
{
    int ret = 0;
    int r0 = Chara_GetHp(unit->actor);
    if (!(r0 > 0)) {
        if (!(unit->downed != 0)) {
            ret = 1;
        }
    }
    return ret;
}

void BattleUnit_RefreshIdle(BattleUnit *unit)
{
    int r = 0;
    if (unit->motionId == 1001 && BattleUnit_IsHealthy(unit) == 0)
        r = 1;
    else if (unit->motionId == 1002 && BattleUnit_IsHealthy(unit) != 0)
        r = 1;
    if (r)
        BattleUnit_StartAction(unit, 0);
}

void BattleUnit_StartMotionCamera(BattleUnit *unit, int arg1)
{
    int target = (int)CamBank_Find((CamBank *)unit->camBank, arg1);
    if (target) {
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
        camera->camAnim = target;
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

void BattleUnit_SetTurnTarget(BattleUnit *unit, int turnTarget, int arg2)
{
    int new_var;
    new_var = (arg2 & 0xFF) != 0;
    unit->turnTarget = turnTarget;
    unit->turnMode = (int)new_var;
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
    Vfpu_Vec3Sub(&delta, &point, (const Vec3A *)Actor_BackupPos(unit->actor));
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

int BattleUnit_GetTurnTargetPos(BattleUnit *unit, int k, void *o)
{
    V *pa;
    int r = 0;
    V c;
    V *pc = &c;
    switch (k) {
    case 0:
        break;
    case 1: {
        BattleUnit *foe = unit->foe;
        if (foe) {
            V t(foe->position);
            *((V *)o) = t;
            r = 1;
        }
        break;
    }
    case 2: {
        int j = -1;
        Battle *battle = Battle_Get();
        if (battle) {
            int e = unit->side;
            if (e == 0 && battle->unitArray.At(2))
                j = 2;
            else if (e == 1 && battle->unitArray.At(3))
                j = 3;
            else if (2 == e && battle->unitArray.At(0))
                j = 0;
            else if (e == 3 && battle->unitArray.At(1))
                j = 1;
        }
        if (j != -1) {
            BattleUnit *partner;
            partner = battle->unitArray.At(j);
            V t(partner->position);
            *((V *)o) = t;
            r = 1;
        }
        break;
    }
    case 3:
        *((V *)o) = *(V *)&unit->turnPoint;
        r = 1;
        break;
    case 4: {
        BattleUnit *self = unit;
        V *q = (V *)Actor_BackupPos(unit->actor);
        V a(*q);
        pa = &a;
        V b(self->position);
        V *pb = &b;
        if (!(a.x == b.x && a.y == b.y && a.z == b.z)) {
            *((V *)o) = b;
            r = 1;
        }
        break;
    }
    case 5:
        GetTurnTargetPosCopy(c, ((Cam *)g_Camera)->eye);
        *((V *)o) = c;
        r = 1;
        break;
    case 6:
        GetTurnTargetPosCopy(c, ((Cam *)g_Camera)->target);
        *((V *)o) = c;
        r = 1;
        break;
    }
    return r;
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
    Mat4 m;
    BattleUnit_GetEffectMatrix(&m, unit, kind, (Pos3W *)offset);
    float x = m.m[12], y = m.m[13], z = m.m[14];
    out->x = x;
    out->y = y;
    out->z = z;
}

void BattleUnit_ClearEvents(BattleUnit *action, int arg1)
{
    BattleUnit_ReleaseHougu(action);
    List_ClearNoFail_0899EFF8((ListHead *)&action->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&action->messages);
    List_ClearNoFail_0899F058((ListHead *)&action->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&action->events11DC);
    List_ClearNoFail_0899F118((ListHead *)&action->events11E0);
    List_ClearNoFail_0899F178((ListHead *)&action->events11E8);
    List_ClearNoFail_0899F1D8((ListHead *)&action->events11EC);
    List_ClearNoFail_0899F238((ListHead *)&action->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&action->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&action->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&action->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&action->events1200);
    List_ClearNoFail_0899F418((ListHead *)&action->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&action->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&action->events120C);
    List_ClearNoFail_0899F538((ListHead *)&action->events1210);
    List_ClearNoFail_0899F598((ListHead *)&action->events1214);
    List_ClearNoFail_0899F5F8((ListHead *)&action->events1218);
    List_ClearNoFail_0899F658((ListHead *)&action->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&action->events1220);
    List_ClearNoFail_0899F718((ListHead *)&action->events1224);
    List_ClearNoFail_0899F778((ListHead *)&action->events1228);
    List_ClearNoFail_0899F7D8((ListHead *)&action->events122C);
    List_ClearNoFail_0899F838((ListHead *)&action->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&action->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&action->events1238);
    List_ClearNoFail_0899F958((ListHead *)&action->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&action->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&action->events1244);
    BattleUnit_DeleteAllEffects(action);
    GameCamera_HaltShake(g_Camera);
    BattleUnit_Show(action, 1, 0, 0);
    BattleUnit_Show(action, 1, 1, 0);

    Battle *battle = Battle_Get();
    if (battle) {
        battle->timeFlags &= ~BATTLE_TIME_FROZEN;
    }
    BattleUnit_ResetWeapons(action, 1);
    if (BattleEffect_GetFieldSlot() == 3) {
        BattleUnit_ChangeField(action, -1, 0);
    }

    g_BattleFadeEffect->time = g_BattleFadeEffect->length = -1;

    BattleUnit_Hold(action, 0, 0, 0);
    BattleUnit_Hold(action, 0, 1, 0);
    BattleUnit_StartFieldFade(action, 1, 0, 0);
    Model *display = &action->actor->model;
    action->fadeFlags = 0;
    display->alpha = 0xFF;
    display->flags |= MODEL_ALPHA_SET;
    BattleUnit_MoveTo(action, 1, 0, 0, 0.0f, 0.0f, 0.0f);
    BattleUnit_StartAction(action, 0);
    Script_Update((Script *)action->script, 1);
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
    Vec3WA z;
    unit->side = side;
    unit->kind = -1;
    unit->role = 0;
    unit->baseId = 0x22;
    z.x = z.y = z.z = 0.0f;
    unit->position = z;
    unit->rotation = z;
    unit->state = unit->lastState = -1;
    unit->frame = 0;
    unit->moveStart = unit->moveTarget = unit->position;
    unit->moveTime = 0;
    unit->moveLength = 0;
    unit->turnTarget = 0;
    unit->turnMode = 0;
    unit->turnPoint = z;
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
    unit->savedPosition = z;
    unit->positionSaved = 0;
    unit->speed = 2.0f;
    unit->frames = 10;
    unit->reactFlags = unit->held = 0;
    unit->condFlags = 0;
    unit->chainRateBonus = unit->chargeLevel = 0;
    unit->propVisible = 0;
    List_ClearNoFail_0899FE38((ListHead *)&unit->patterns);
    List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
    List_ClearNoFail_0899F118((ListHead *)&unit->events11E0);
    List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->events11EC);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)(&unit->weaponEvents));
    List_ClearNoFail_0899F4D8((ListHead *)&unit->events120C);
    List_ClearNoFail_0899F538((ListHead *)&unit->events1210);
    List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
    List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
    List_ClearNoFail_0899F718((ListHead *)(&unit->events1224));
    List_ClearNoFail_0899F778((ListHead *)&unit->events1228);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
    List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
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
    Vec3W *from = ((Vec3W *)&unit->position), *b = ((Vec3W *)&unit->rotation);
    if (!unit->ready) {
        (*(Vec3W *)&unit->actor->prevPosition) = *from;
        (*(Vec3W *)&unit->actor->prevRot) = *b;
    }
    BattleUnit_UpdateMove(unit);
    BattleUnit_UpdateTurn(unit);
    Actor_SetPosVec(unit->actor, from);
    Actor_SetRotationVec(unit->actor, b);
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

int BattleUnit_PlayStateMotion(BattleUnit *unit, unsigned int k)
{
    int r;
    unit->actionFlags = 0;
    switch (k) {
    case 0:
        r = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
    case 1:
        r = 0x3EB;
        break;
    case 2:
        r = 0x3EC;
        break;
    case 3:
        r = BattleUnit_IsHealthy(unit) ? 0x3F3 : 0x3F2;
        break;
    case 4:
        r = 0x3ED;
        break;
    case 6:
        r = 0x3EF;
        break;
    case 7:
        r = 0x3F1;
        break;
    case 8:
        r = 0x4BB;
        break;
    case 9:
        r = 0x4BD;
        break;
    case 10:
        r = 0x4BE;
        break;
    case 11:
        r = 0x4BF;
        break;
    case 12:
        r = 0x4B0;
        break;
    case 13:
        r = 0x4B1;
        break;
    case 14:
        r = 0x4B2;
        break;
    case 15:
        r = 0x4C4;
        break;
    case 16:
        r = 0x4C5;
        break;
    case 17:
        r = 0x4C6;
        break;
    case 18:
        r = 0x4CE;
        break;
    case 19:
        r = 0x4CF;
        break;
    case 20:
        r = 0x514;
        break;
    case 21:
        r = 0x51E;
        break;
    case 22:
        r = 0x528;
        break;
    case 23:
        r = 0x532;
        break;
    case 24:
        r = 0x578;
        break;
    case 25:
        r = 0x582;
        break;
    case 26:
        r = 0x58C;
        break;
    case 27:
        r = 0x596;
        break;
    case 28:
        r = 0x5A0;
        break;
    case 29:
        r = 0x5AA;
        break;
    case 30:
        r = 0x514;
        break;
    case 31:
        r = 0x640;
        break;
    case 32:
        r = 0x640;
        break;
    case 33:
        r = 0x5DC;
        break;
    case 34:
        r = 0x5E6;
        break;
    case 35:
        r = 0x5E8;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        r = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
    default:
        r = 0x3E8;
        break;
    }
    return r;
}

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
                BattleHud_SetHelpText(battle->hud, (int)(entry + 8), 0);
        }
        break;
    }
    case ACTION_SOURCE_SKILL: {
        int skill = action.source.skill;
        BattleUnit_RunSkillScript(unit, skill);
        int effect = SkillData_Get28(skill);
        if (effect != -1)
            BattleUnit_PlayVoice(unit, effect, 0);
        const char *first = (const char *)ChaData_Text0(skill);
        const char *second = ChaData_Text1(skill);
        int different = strcmp(first, second) != 0;
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_SetHelpText(battle->hud, (int)ChaData_Text1(skill), (void *)different);
        break;
    }
    }
    unit->pending = 2;
}

inline void Mul(Pos3W &o, const Pos3W &a, float k)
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
        if (Bt((const int (*)[3])(unit->effects), i, 0x18))
            n++;
    return n > 0;
}

inline int Cmd(Battle *battle, int i)
{
    int *p = battle->actions;
    p += i;
    return *p;
}

inline void Vis(Actor *actor, unsigned char v)
{
    actor->model.motionPaused = v;
}

FORCE_INLINE void StartStepMove(BattleUnit *unit)
{
    unit->moveTime = 0;
    unit->moveLength = unit->frames;
    (*(Pos3W *)&unit->moveStart) = (*(Pos3W *)&unit->position);
    if (unit->state == 1) {
        if (!CharaId_HasAdvanceCam(unit->kind)) {
            Pos3W p, h, n, d;
            Pos3W *work = &d, *pp = &p;
            BattleUnit_GetForward(unit, (Vec3 *)work);
            Normalize(n, d);
            Mul(h, n, unit->speed);
            Add(p, (*(Pos3W *)&unit->position), h);
            (*(Pos3W *)&unit->moveTarget) = p;
        } else
            BattleUnit_StartMotionCamera(unit, 0x3EB);
    } else if (!CharaId_HasReturnCam(unit->kind)) {
        Pos3W p, h, m, n, d;
        Pos3W *work = &d, *pp = &p;
        BattleUnit_GetForward(unit, (Vec3 *)work);
        Normalize(n, d);
        m.x = -n.x;
        m.y = -n.y;
        m.z = -n.z;
        Mul(h, m, unit->speed);
        Add(p, (*(Pos3W *)&unit->position), h);
        (*(Pos3W *)&unit->moveTarget) = p;
    }
}

static inline void PlayStateMotionAndVoice(BattleUnit *unit, int arg)
{
    int ac = arg;
    if (ac == 0)
        ac = BattleUnit_PlayStateMotion(unit, unit->state);
    if (ac != 0x3E8)
        BattleUnit_PlayMotion(unit, ac, 0);
    Vis(unit->actor, 0);
    if (unit->state >= 0x24 && unit->state < 0x29)
        BattleUnit_Update(unit);
    if (unit->state == 4 && BattleUnit_IsServant(unit) && !Any(unit))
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

FORCE_INLINE void PrepareStateChange(BattleUnit *unit, int st)
{
    if (unit->positionSaved && unit->state != st && Battle_Get()) {
        (*(Pos3W *)&unit->position) = (*(Pos3W *)&unit->savedPosition);
        BattleUnit_SetTurnTarget(unit, 1, 1);
        unit->positionSaved = 0;
    }

    int hit = 0;
    if (st == 0x1F) {
        int k = unit->kind, cur = unit->state;
        if (k == CHARA_SABER || k == CHARA_CASTER || k == CHARA_CU_CHULAINN || k == 0x16 || k == CHARA_MELTLILITH ||
            k == CHARA_BB || k == CHARA_BB_MOONCANCER || k == CHARA_PASSIONLIP || k == CHARA_KIARA ||
            k == CHARA_KARNA || k == CHARA_ELIZABETH || k == CHARA_ELIZABETH_2 || k == CHARA_GILGAMESH ||
            k == CHARA_ELIZABETH_PARTNER || k == CHARA_ARCHER || k == CHARA_ARCHER_3 || k == CHARA_CASTER_3)
            hit = 1;
        if (cur != st)
            (*(int *)((char *)unit + 0x12A0))++;
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && st == 0x1F && unit->state != st)
        Layout_PlayMotion((Layout *)((int *)unit->layout), 0, 1, 0);
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && (st == 0x1D))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH_2) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH_PARTNER) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_CASTER) && (st == 0x1C))
        hit = 1;
    if ((unit->kind == CHARA_GILGAMESH) && (st == 0x18))
        hit = 1;
    if ((unit->kind == CHARA_PASSIONLIP) && (st == 0x18 || st == 0x19))
        hit = 1;
    if ((unit->kind == CHARA_MELTLILITH) && (st == 0x14 || st == 0x15 || st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_BB || unit->kind == CHARA_BB_MOONCANCER) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_KARNA) && (st == 0x19))
        hit = 1;
    if ((unit->kind == CHARA_KIARA) && (st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x10) && (st == 0x19))
        hit = 1;
    if ((unit->kind == 0x61 || unit->kind == 0x62 || unit->kind == 0x63 || unit->kind == 0x64 || unit->kind == 0x65) &&
        (st == 0x18))
        hit = 1;
    if ((unit->kind == CHARA_SABER) && (st == 0x1A || st == 0x1B))
        hit = 1;
    if (hit && !unit->positionSaved) {
        Pos3W t, z;
        Pos3W *pt = &t, *pz = &z;
        unit->positionSaved = 1;
        PutPos(unit, &t);
        (*(Pos3W *)&unit->savedPosition) = t;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        (*(Pos3W *)&unit->position) = z;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        (*(Pos3W *)&unit->rotation) = t;
        Actor_SetRotationVec(unit->actor, (Pos3W *)&unit->rotation);
        BattleUnit_SetTurnTarget(unit, 0, 0);
        BattleUnit_Update(unit);
    }
}

void BattleUnit_SetState(BattleUnit *unit, int st, int arg)
{
    if (st < 0 || st >= 0x29)
        return;
    if ((st == 1 || st == 2) && (unit->kind == CHARA_KIARA || unit->kind == CHARA_BB))
        return;

    if (unit->kind == 0x19 && unit->master && unit->master->kind == 6 && unit->state == 0x1F)
        BattleUnit_Show(unit->master, 0, 0, 0);
    if (unit->kind == CHARA_CU_CHULAINN && unit->state == 0x1F && unit->foe)
        BattleUnit_ClearEvents(unit->foe, 0);
    PrepareStateChange(unit, st);
    if (unit->kind == CHARA_ARCHER && st == 0x1C) {
        Battle *battle = Battle_Get();
        if (battle) {
            int c = Cmd(battle, battle->actionIdx);
            if (c != 11 && c != 12)
                BattleUnit_Show(unit, 0, 1, 0);
        }
    }
    if (!(unit->state >= 0x24 && unit->state < 0x29))
        unit->lastState = unit->state;
    unit->state = st;
    unit->frame = 0;
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
    List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
    List_ClearNoFail_0899F118((ListHead *)&unit->events11E0);
    List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->events11EC);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&unit->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&unit->events120C);
    List_ClearNoFail_0899F538((ListHead *)&unit->events1210);
    List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
    List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
    List_ClearNoFail_0899F718((ListHead *)&unit->events1224);
    List_ClearNoFail_0899F778((ListHead *)&unit->events1228);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
    List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
    unit->held = 0;
    Actor_SetSpeed(unit->actor, 1.0f);
    switch (st) {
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
    PlayStateMotionAndVoice(unit, arg);
}

inline BattleSide *Sd(Battle *battle, int i)
{
    BattleSide *battleSide = battle->side;
    return &battleSide[i];
}

int BattleUnit_PlayActionVoice(BattleUnit *unit, int mode)
{
    int k = unit->kind;
    int res = -1, id = res;
    bool sv = k == CHARA_SABER || k == CHARA_ARCHER || k == CHARA_CASTER || k == CHARA_GILGAMESH;
    int alt = Story_IsEarly();
    if (sv && Flag_Get(FLAG_AI_MOTIONS_OFF))
        return res;
    Rng r;
    switch (mode) {
    case 0:
        if (sv) {
            int t[3] = {0, 1, 2};
            int n = 3;
            id = t[r.Next() % n];
        } else
            id = 0;
        break;
    case 1:
        id = 3;
        break;
    case 2:
        id = 4;
        break;
    case 3:
        if (sv)
            id = alt ? 5 : 6;
        else
            id = 5;
        break;
    case 12:
        if (sv)
            id = alt ? 0x27 : 0x28;
        break;
    case 4:
        if (sv) {
            int t[2] = {7, 8};
            int n = 2;
            id = t[r.Next() % n];
        } else
            id = 7;
        break;
    case 13:
        if (sv)
            id = 9;
        break;
    case 5:
        if (sv) {
            int t[5] = {0, 1, 2, 10, 11};
            int n = 5;
            id = t[r.Next() % n];
        } else {
            int t[2] = {10, 0};
            int n = 2;
            id = t[r.Next() % n];
        }
        break;
    case 14:
        if (sv)
            id = 0xC;
        break;
    case 6:
        if (sv) {
            int t[3] = {13, 14, 15};
            int n = 3;
            id = t[r.Next() % n];
        } else
            id = 13;
        break;
    case 7: {
        bool low = false;
        Battle *battle = Battle_Get();
        if (battle && unit->side < 2) {
            if (unit->side < 2) {
                int hp = Sd(battle, unit->side)->startHp;
                int cur = Chara_GetHp(unit->actor);
                if (cur < hp) {
                    int max = Chara_GetMaxHp(unit->actor);
                    float p = BattleUnit_GetHpPercent((float)(hp - cur), (float)max);
                    if (sv && p >= 25.0f)
                        low = true;
                    else if (!sv && p >= 5.0f)
                        low = true;
                }
            } else
                low = false;
        }
        if (low)
            id = 0x13;
        else if (sv) {
            int t[3] = {16, 17, 18};
            int n = 3;
            id = t[r.Next() % n];
        } else {
            int t[2] = {16, 17};
            int n = 2;
            id = t[r.Next() % n];
        }
        break;
    }
    }
    if (id != -1)
        res = CharaSound_PlaySe(unit->kind, id, 0, 0x7F, 0x40);
    return res;
}

inline int Cn(Rng &g, int a, int b)
{
    int i = g.Next() % 2;
    int r;
    if (i == 0)
        r = a;
    else
        r = b;
    return r;
}

inline int Is4(int id)
{
    if (id == CHARA_SABER || id == CHARA_ARCHER || id == CHARA_CASTER || id == CHARA_GILGAMESH)
        return 1;
    return 0;
}

inline int Fv(BattleUnit *unit)
{
    int v = 0x48;
    BattleUnit *foe;
    if (unit->kind == CHARA_GAWAIN_2 && (foe = unit->foe) && foe->master && foe->GetMaster()->kind == 1)
        v = 0x49;
    return v;
}

int BattleUnit_PlayVoice(BattleUnit *unit, int kind, int x)
{
    int r = -1;
    int v = r;
    int id = unit->kind;
    int p = Is4(id);
    int bd = Story_IsEarly();
    int n;
    if (p && Flag_Get(FLAG_AI_MOTIONS_OFF)) {
        switch (kind) {
        case 0:
            v = 0xA8;
            break;
        case 1:
            v = 0xA9;
            break;
        case 2:
            v = 0xAA;
            break;
        case 3:
            v = 0xAB;
            break;
        case 4:
            v = 0xAC;
            break;
        case 5:
            v = 0xAD;
            break;
        case 6:
            v = 0xAE;
            break;
        case 0x2D:
            v = 0xAF;
            break;
        case 0x2E:
            v = 0xB0;
            break;
        case 7:
            v = unit->kind == CHARA_CASTER ? 0x32 : 0x31;
            break;
        }
        if (v != -1)
            r = CharaSound_PlayVoice(unit->kind, v, 0, 0x7F);
    } else {
        Rng g;
        switch (kind) {
        case 0x0:
            v = g.Next() % 100 < 50 ? 0x21 : 0x22;
            break;
        case 0x1:
            v = g.Next() % 100 < 50 ? 0x23 : 0x24;
            break;
        case 0x2:
            v = g.Next() % 100 < 50 ? 0x25 : 0x26;
            break;
        case 0x3:
            v = g.Next() % 100 < 50 ? 0x27 : 0x28;
            break;
        case 0x4:
            v = g.Next() % 100 < 50 ? 0x29 : 0x2A;
            break;
        case 0x5:
            v = g.Next() % 100 < 50 ? 0x2B : 0x2C;
            break;
        case 0x6:
            v = g.Next() % 100 < 50 ? 0x2D : 0x2E;
            break;
        case 0x2D:
            v = g.Next() % 100 < 50 ? 0x96 : 0x97;
            break;
        case 0x2E:
            v = g.Next() % 100 < 50 ? 0x98 : 0x99;
            break;
        case 7:
            if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3)
                v = 0x2F;
            else
                v = g.Next() % 100 < 50 ? 0x2F : 0x30;
            break;
        case 8:
            v = 0x37;
            break;
        case 9:
            if (p)
                v = bd ? 0x38 : 0x39;
            else
                v = 0x38;
            break;
        case 0xA:
            if (p)
                v = Cn(g, 0x3A, 0x3B);
            break;
        case 0x18:
            v = 0xB4;
            break;
        case 0x17:
            v = 0xB3;
            break;
        case 0xB:
            v = 0xB1;
            break;
        case 0xC:
            v = 0xB2;
            break;
        case 0x2F:
            v = 0x57;
            break;
        case 0x30:
            v = 0x58;
            break;
        case 0x31:
            v = 0x59;
            break;
        case 0x33:
            v = 0x5B;
            break;
        case 0x34:
            v = 0x6A;
            break;
        case 0xE:
            if (p) {
                if (bd) {
                    int a[3];
                    a[0] = 0x48;
                    a[1] = 0x49;
                    a[2] = 0x4A;
                    n = 3;
                    v = a[g.Next() % n];
                } else if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                    int a[3];
                    a[0] = 0x4B;
                    a[1] = 0x4C;
                    a[2] = 0xBE;
                    n = 3;
                    v = a[g.Next() % n];
                } else {
                    int a[3];
                    a[0] = 0x4B;
                    a[1] = 0x4C;
                    a[2] = 0x4D;
                    n = 3;
                    v = a[g.Next() % n];
                }
            } else {
                v = Fv(unit);
            }
            break;
        case 0xF:
            if (p) {
                if (bd) {
                    if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                        int a[3];
                        a[0] = 0x4E;
                        a[1] = 0x4F;
                        a[2] = 0xBF;
                        n = 3;
                        v = a[g.Next() % n];
                    } else {
                        int a[3];
                        a[0] = 0x4E;
                        a[1] = 0x4F;
                        a[2] = 0x50;
                        n = 3;
                        v = a[g.Next() % n];
                    }
                } else {
                    int a[3];
                    a[0] = 0x51;
                    a[1] = 0x52;
                    a[2] = 0x53;
                    n = 3;
                    v = a[g.Next() % n];
                }
            } else if (unit->actor->charaId == 0x67) {
                if (!g_UnitVoicesPlayed) {
                    int a[2];
                    a[0] = 0x57;
                    a[1] = 0x58;
                    n = 2;
                    int i = g.Next() % n;
                    v = a[i];
                    if (i == 0)
                        g_UnitVoicesPlayed |= 1;
                    else
                        g_UnitVoicesPlayed |= 2;
                } else if (!(g_UnitVoicesPlayed & 1)) {
                    v = 0x57;
                    g_UnitVoicesPlayed |= 1;
                } else if (!(g_UnitVoicesPlayed & 2)) {
                    v = 0x58;
                    g_UnitVoicesPlayed |= 2;
                }
            } else
                v = 0x4E;
            break;
        case 0x1D:
            v = unit->actor->charaId == 0x44 ? 0x9A : 0x60;
            break;
        case 0x1E:
            v = unit->actor->charaId == 0x44 ? 0x9B : 0x61;
            break;
        case 0x10:
            v = 0x54;
            break;
        case 0x11:
            v = g.Next() % 2 == 0 ? 0x55 : 0x56;
            break;
        case 0x1F:
            v = unit->actor->charaId == 0x44 ? 0x9D : 0x63;
            break;
        case 0x20:
            v = unit->actor->charaId == 0x44 ? 0x9C : 0x62;
            break;
        case 0x13:
            if (p) {
                if (bd) {
                    int a[4];
                    a[0] = 0x14;
                    a[1] = 0x17;
                    a[2] = 0x16;
                    a[3] = 0x19;
                    n = 4;
                    v = a[g.Next() % n];
                } else {
                    int a[4];
                    a[0] = 0x15;
                    a[1] = 0x18;
                    a[2] = 0x16;
                    a[3] = 0x19;
                    n = 4;
                    v = a[g.Next() % n];
                }
            } else
                v = Cn(g, 0x14, 0x15);
            break;
        case 0x14:
            if (p) {
                v = bd ? 0x1A : 0x1B;
            } else {
                if (id == CHARA_ELIZABETH) {
                    v = Cn(g, 0x1A, 0xB5);
                    break;
                }
                v = 0x1A;
            }
            break;
        case 0x15:
            v = 0x20;
            break;
        case 0x16:
            if (p) {
                if (bd) {
                    int a[2];
                    a[0] = 0x1C;
                    a[1] = 0x1E;
                    n = 2;
                    v = a[g.Next() % n];
                } else {
                    int a[2];
                    a[0] = 0x1D;
                    a[1] = 0x1F;
                    n = 2;
                    v = a[g.Next() % n];
                }
            } else {
                if (id == CHARA_ELIZABETH_PARTNER) {
                    v = Cn(g, 0x1C, 0x1D);
                    break;
                }
                v = 0x1C;
            }
            break;
        case 0x19:
            if (unit->kind == CHARA_ELIZABETH_PARTNER)
                v = 0x40;
            else if (bd) {
                int a[2];
                a[0] = 0x40;
                a[1] = 0x42;
                n = 2;
                v = a[g.Next() % n];
            } else if (unit->kind == CHARA_SABER && unit->master && unit->master->kind == 1) {
                int a[2];
                a[0] = 0x41;
                a[1] = 0x44;
                n = 2;
                v = a[g.Next() % n];
            } else {
                int a[2];
                a[0] = 0x41;
                a[1] = 0x43;
                n = 2;
                v = a[g.Next() % n];
            }
            break;
        case 0x1A:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                int a[4];
                a[0] = 0xB6;
                a[1] = 0xB7;
                a[2] = 0xB8;
                a[3] = 0xB9;
                n = 4;
                v = a[g.Next() % n];
            } else if (bd) {
                int a[2];
                a[0] = 0xB6;
                a[1] = 0xB7;
                n = 2;
                v = a[g.Next() % n];
            } else {
                int a[2];
                a[0] = 0xB8;
                a[1] = 0xB9;
                n = 2;
                v = a[g.Next() % n];
            }
            break;
        case 0x1B:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                int a[2];
                a[0] = 0xBA;
                a[1] = 0xBB;
                n = 2;
                v = a[g.Next() % n];
            } else
                v = bd ? 0xBA : 0xBB;
            break;
        }
        if (v != -1)
            r = CharaSound_PlayVoice(unit->kind, v, 0, 0x7F);
    }
    return r;
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void HalfD(Vec3WA &o, const Vec3WA &a, int m)
{
    const Vec3WA *result = &a;
    Vec3WA r;
    float k = (float)(m / 2);
    Vfpu_Vec3Scale(&r, result, 1.0f / k);
    Copy(o, r);
}

inline void Half(Vec3WA &o, const Vec3WA &a, int m)
{
    const Vec3WA *result = &a;
    Vec3WA r;
    m /= 2;
    Vfpu_Vec3Scale(&r, result, (float)m);
    Copy(o, r);
}

inline void Rot(Vec3WA &q, const Vec3WA &a, const Vec3WA &b, float k, Vec3WA &n)
{
    Vec3WA *w = &q;
    Sub(n, a, b);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&n, k);
}

int BattleUnit_StepMove(BattleUnit *unit, int mode, int n)
{
    Vec3WA p, a, b, c, d, e, q;
    Vec3WA *pp = &p, *pe = &e;
    if (n < unit->moveTime)
        return 1;
    switch (mode) {
    case 0:
        Sub(c, unit->moveTarget, unit->moveStart);
        Mul(b, c, (float)unit->moveTime);
        Mul(a, b, 1.0f / (float)n);
        Add(p, unit->moveStart, a);
        unit->position = p;
        break;
    case 1:
        Sub(a, unit->moveTarget, unit->moveStart);
        Half(b, a, (n + n - unit->moveTime + 1) * unit->moveTime);
        HalfD(c, b, (n + 1) * n);
        Add(p, unit->moveStart, c);
        unit->position = p;
        break;
    case 2:
        Sub(a, unit->moveTarget, unit->moveStart);
        Half(b, a, (unit->moveTime - 1) * unit->moveTime);
        HalfD(c, b, (n - 1) * n);
        Add(p, unit->moveStart, c);
        unit->position = p;
        break;
    case 3:
    case 4:
        float k = 20.0f / (float)n * 0.01745329252f;
        if (mode == 3)
            k = -k;
        Rot(q, unit->position, unit->moveTarget, k, d);
        Add(e, q, unit->moveTarget);
        unit->position = e;
        break;
    }
    int t = unit->moveTime;
    int r = t >= n;
    unit->moveTime = t + 1;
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
    int ret = 0;
    if (unit != 0) {
        int r0 = Chara_GetHp((Actor *)(*(int *)&unit->actor));
        ret = (0 < r0);
    }
    return ret;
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
            Vec3_NormalizeXZ(&delta, &direction);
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

inline void AddC(int &a, int v)
{
    a += v;
}

inline bool Any(BattleUnit *unit, int f)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt((const int (*)[3])((int *)&unit->effects), i, f))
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
        else if (!((ActionBytes *)&action)->v[0x20] && Any(battle, 0x18))
            action.hp = 0;
        if (aid == 0x22) {
            unit->damageTotal += action.mp;
            unit->hitFlags |= HIT_MP_DAMAGE;
        } else
            unit->damageTotal += action.hp;
        if (!((ActionBytes *)&action)->v[0x20])
            AddC(unit->turnDamage, action.hp);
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
        } else if (ok && action.source.kind == ACTION_SOURCE_SKILL && Any(battle, 0x16)) {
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

inline void PlayVoice(int id, int ch, unsigned char z, int x, int y)
{
    Sound_PlayVoice(g_Sound, id, ch, z, x, y);
}

inline int Slot(BattleUnit *unit)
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
            sprintf(path, s_pack_btl_s_hougu, Slot(unit), n);
        }
    } else {
        sprintf(path, s_pack_btl_s_1d_hougu, Slot(unit), n);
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

void BattleUnit_ResetWeapons(BattleUnit *unit, int arg1)
{
    BattleUnit *unitValue = unit;
    BattleUnit *unitValueValue = unitValue;
    int q_kind = unitValue->kind;
    if (q_kind == CHARA_ARCHER) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_GILGAMESH) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_KARNA) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 2, 0);
    } else if (q_kind == 22) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 0);
    } else if (Chara_GetKind(((Actor *)unitValue->actor)) == 1) {
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 1);
    }
    Actor_SetHands((Actor *)unitValueValue->actor, 0, 1, 0);
    Actor_SetHands((Actor *)unitValueValue->actor, 1, 1, 0);
    if (Chara_GetKind((Actor *)unitValueValue->actor) != 2) {
        int enable = 0;
        if (unitValueValue->kind != 22 && unitValueValue->kind != 8)
            enable = 1;
        if ((unsigned char)enable)
            Actor_SelectFace((Actor *)unitValueValue->actor, 1);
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

inline void Vs(Vec3WA *result)
{
    Vec3WA t;
    t.x = t.y = t.z = 0.0f;
    *result = t;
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
    unit->script = (void *)(unit->hitExtra = 0);
    unit->houguCond1 = unit->houguJoin1 = unit->houguCond2 = unit->houguJoin2 = unit->houguCond3 = unit->houguValue1 =
        unit->houguValue2 = unit->houguValue3 = 0;
    InitList(&unit->patterns);
    InitList(&unit->cameraEvents);
    InitList(&unit->events11DC);
    InitList(&unit->events11E0);
    InitList(&unit->events11E8);
    InitList(&unit->events11EC);
    InitList(&unit->effectEvents);
    InitList(&unit->events11F4);
    InitList(&unit->events11F8);
    InitList(&unit->events11FC);
    InitList(&unit->events1200);
    InitList(&unit->handEvents);
    InitList(&unit->weaponEvents);
    InitList(&unit->events120C);
    InitList(&unit->events1210);
    InitList(&unit->events1214);
    InitList(&unit->events1218);
    InitList(&unit->events121C);
    InitList(&unit->events1220);
    InitList(&unit->events1224);
    InitList(&unit->events1228);
    InitList(&unit->events122C);
    InitList(&unit->moveEvents);
    InitList(&unit->events1234);
    InitList(&unit->events1238);
    InitList(&unit->events123C);
    InitList(&unit->textEvents);
    InitList(&unit->events1244);
    unit->chainRateBonus = 0;
    InitList(&unit->messages);
    Vec3WA *bq = &unit->skillHitPosition;
    unit->skillHitSound = unit->skillHitBone = unit->skillHitEffect = unit->skillHitAddsEffect = unit->skillHitAction =
        -1;
    unit->skillHitFrame = -1;
    unit->skillHitSource = 0;
    Vs(bq);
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
    Layout_Init((Layout *)((int *)unit->layout));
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

inline int Flag(Battle *battle, int i)
{
    unsigned char *p = battle->undying;
    p += i;
    return *p;
}

void BattleUnit_Update(BattleUnit *unit)
{
    int run = 0;
    if (unit->held > 0) {
        unit->held--;
        run = 1;
    } else if (unit->held < 0)
        run = 1;
    if (((Base *)unit->actor) && !run) {
        BattleUnit_UpdateIdleMotion(unit);
        BattleUnit_UpdateTransform(unit);
        ((Base *)unit->actor)->Tick();
        BattleUnit_UpdateEffects(unit);
        unit->frame++;
    }
    if (unit->fadeFlags) {
        Battle *battle = Battle_Get();
        if (!battle || !Flag(battle, unit->side)) {
            float t = 1.0f;
            if (unit->fadeFrames == 0) {
                if (unit->fadeFlags & UNIT_FADES_IN) {
                    Model *model = (Model *)&((Base *)unit->actor)->model;
                    model->alpha = 0xFF;
                    model->flags |= MODEL_ALPHA_SET;
                } else if (unit->fadeFlags & UNIT_FADES_OUT) {
                    Model *model = (Model *)&((Base *)unit->actor)->model;
                    model->alpha = 0;
                    model->flags |= MODEL_ALPHA_SET;
                }
                unit->fadeFlags = 0;
            } else {
                float k = (float)unit->fadeFrame / (float)unit->fadeFrames;
                if (unit->fadeFlags & UNIT_FADES_IN)
                    t = Lerp(0.0f, 1.0f, k);
                else if (unit->fadeFlags & UNIT_FADES_OUT)
                    t = Lerp(1.0f, 0.0f, k);
                switch (unit->fadeKind) {
                case 0:
                    Model *model = (Model *)&((Base *)unit->actor)->model;
                    model->alpha = (int)(t * 255.0f);
                    model->flags |= MODEL_ALPHA_SET;
                    break;
                case 1:
                    unsigned char c = (int)(t * 255.0f);
                    switch (unit->kind) {
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                        Model_SetMaterialAlphaByName((Model *)(&((Base *)unit->actor)->model), (int)s_e_shi_M, c);
                        Model_SetMaterialAlphaByName(
                            (Model *)(&((Base *)unit->actor)->model), (int)s_e_shi_M_IES_CULL_NONE, c);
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
        Layout_Update((Layout *)((int *)unit->layout));
    if (unit->kind == CHARA_ARCHER && unit->state == 0x1C) {
        if (unit->frame == 0x89 || unit->frame == 0x8B || unit->frame == 0x8D) {
            if (Battle_IsSkillClashFor(unit->side, 0) || Battle_IsExtraAttackFor(unit->side))
                BattleUnit_CreateEffect(unit, 0x1002000, 0x19, -1, 0, 0);
        }
        if (unit->frame == 0x88 && Battle_IsSkillClashFor(unit->side, (int)((void *)1)))
            BattleUnit_Show(unit, 1, 0, 0);
    }
    if (unit->prop) {
        BattleProp_Update((BattleProp *)unit->prop);
        if (unit->kind == CHARA_KIARA) {
            Mat4A m;
            Model_GetWorldMatrixById((Model *)(&((Base *)unit->actor)->model), 0x3E7, &m);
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
    DestroyList<List_ClearNoFail_0899FA18>(&unit->events1244);
    DestroyList<List_ClearNoFail_0899F9B8>(&unit->textEvents);
    DestroyList<List_ClearNoFail_0899F958>(&unit->events123C);
    DestroyList<List_ClearNoFail_0899F8F8>(&unit->events1238);
    DestroyList<List_ClearNoFail_0899F898>(&unit->events1234);
    DestroyList<List_ClearNoFail_0899F838>(&unit->moveEvents);
    DestroyList<List_ClearNoFail_0899F7D8>(&unit->events122C);
    DestroyList<List_ClearNoFail_0899F778>(&unit->events1228);
    DestroyList<List_ClearNoFail_0899F718>(&unit->events1224);
    DestroyList<List_ClearNoFail_0899F6B8>(&unit->events1220);
    DestroyList<List_ClearNoFail_0899F658>(&unit->events121C);
    DestroyList<List_ClearNoFail_0899F5F8>(&unit->events1218);
    DestroyList<List_ClearNoFail_0899F598>(&unit->events1214);
    DestroyList<List_ClearNoFail_0899F538>(&unit->events1210);
    DestroyList<List_ClearNoFail_0899F4D8>(&unit->events120C);
    DestroyList<List_ClearNoFail_0899F478>(&unit->weaponEvents);
    DestroyList<List_ClearNoFail_0899F418>(&unit->handEvents);
    DestroyList<List_ClearNoFail_0899F3B8>(&unit->events1200);
    DestroyList<List_ClearNoFail_0899F358>(&unit->events11FC);
    DestroyList<List_ClearNoFail_0899F2F8>(&unit->events11F8);
    DestroyList<List_ClearNoFail_0899F298>(&unit->events11F4);
    DestroyList<List_ClearNoFail_0899F238>(&unit->effectEvents);
    DestroyList<List_ClearNoFail_0899F1D8>(&unit->events11EC);
    DestroyList<List_ClearNoFail_0899F178>(&unit->events11E8);
    DestroyList<List_ClearNoFail_0899F118>(&unit->events11E0);
    DestroyList<List_ClearNoFail_0899F0B8>(&unit->events11DC);
    DestroyList<List_ClearNoFail_0899F058>(&unit->cameraEvents);
    if (&unit->infoRank)
        DestroyList<List_ClearNoFail_0899FE38>(&unit->patterns);
    DestroyList<List_ClearNoFail_0899EFF8>(&unit->pendingEntries);
    if (f & 1)
        delete (BattleUnit *)unit;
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

inline void SetHd(BattleUnit *unit, const Hd *header)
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

inline void Mv(BattleUnit *unit, int bit, int v)
{
    int k = unit->side;
    int o = unit->ailmentStacks;
    BattleUnit_ClearAilment(unit);
    unit->ailmentStacks = o;
    unit->ailmentFlags |= bit;
    unit->ailmentKind = 3;
    unit->ailmentTurns = -1;
    unit->ailmentValue = v;
    unit->ailmentSource = k;
}

inline const int &Rf(const int &x)
{
    return x;
}

static inline void AddTrapAilment(BattleUnit *unit, Battle *bt)
{
    if (bt) {
        float *pos = 0;
        Bg *field = (Bg *)BgField_Get();
        if (field)
            pos = field->f104;
        if (pos) {
            int x = (int)pos[0], y = (int)pos[1], z = (int)pos[2];
            if (bt->flags & BATTLE_POISON_TRAP_ON) {
                if (unit->side == 0)
                    Mv(unit, AILMENT_POISON, x);
            } else if (bt->flags & BATTLE_STUN_TRAP_ON) {
                if (unit->side == 0)
                    Mv(unit, AILMENT_PARALYSIS, y);
            } else if (bt->flags & BATTLE_ZONE_TRAP_ON) {
                if (unit->side == 0 || unit->side == 1)
                    Mv(unit, AILMENT_WEAKENS_ATTACK, z);
            }
        }
    }
}

static inline void LoadCamerasAndLowerFloaters(BattleUnit *unit)
{
    Chara_LoadCamBank(unit);
    {
        int n = unit->kind;
        if (n == 0x39 || n == 0x3A || n == 0x3B || n == 0x3C || n == 0x3D) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (n == 0x43 || n == 0x44 || n == 0x45 || n == 0x46 || n == 0x47) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (n == 0x4D || n == 0x4E || n == 0x4F || n == 0x50 || n == 0x51) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        } else if (n == 0x35) {
            Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
        }
    }
}

static inline void ReadUnitPattern(int *q, UnitPattern &e)
{
    e.f0 = q[0];
    e.f4 = q[1];
    e.f8 = q[2];
    e.commands[0] = q[3];
    e.rates[0] = q[4];
    e.commands[1] = q[5];
    e.rates[1] = q[6];
    e.commands[2] = q[7];
    e.rates[2] = q[8];
    e.commands[3] = q[9];
    e.rates[3] = q[10];
    e.commands[4] = q[11];
    e.rates[4] = q[12];
    e.commands[5] = q[13];
    e.rates[5] = q[14];
    e.cond.a = q[15];
    e.cond.b = q[16];
    e.cond.c = q[17];
    e.cond.d = q[18];
    e.cond.e = q[19];
    e.cond.f = q[20];
    e.cond.g = q[21];
    e.cond.h = q[22];
    e.weight = q[23];
    e.priority = q[24];
}

void BattleUnit_Load(BattleUnit *unit, int id, int a2, int a3, int a4, int a5, int a6)
{
    unit->kind = id;
    unit->charaId = a2;
    int kd;
    if (unit->side == 0)
        kd = 0;
    else if (unit->side == 1)
        kd = 2;
    else if (unit->side == 2)
        kd = 1;
    else if (unit->side == 3)
        kd = 3;
    else
        kd = 4;
    Actor *actor = Chara_LoadModel(0, kd, Rf(unit->kind), -1, Rf(unit->charaId), 0, a3, a4, 0, a5, a6, 0, 0, 0, 0);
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
        char buf[0x100];
        sprintf(buf, s_battle_Script_chr_s_chrAct_dat, Chara_GetName(CharaId_GetBase(unit->kind)));
        Script_LoadFile(((Script *)unit->script), buf);
        ((Script *)unit->script)->pc = (int *)((Script *)unit->script)->file;
        ((Script *)unit->script)->varCount = 2;
        ((Script *)unit->script)->vars = (int *)Mem_NewArray(((Script *)unit->script)->varCount * 4);
        ((Script *)unit->script)->vars[0] = unit->side;
        unit->actions = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[2]);
        unit->actionTimes = (int)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[3]);
        unit->skills = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[4]);
        unit->items = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[5]);
        ((Script *)unit->script)->subCount = 2;
        ((Script *)unit->script)->subs = (Script *)__vec_new(0, ((Script *)unit->script)->subCount, 0xE0, Script_Init);
        for (int i = 0; i < ((Script *)unit->script)->subCount; i++) {
            ((Script *)unit->script)->subs[i].owner = ((Script *)unit->script);
            ((Script *)unit->script)->subs[i].base = ((Script *)unit->script)->base;
        }
        BattleUnit_StartAction(unit, 0);
        Script_Update(((Script *)unit->script), 1);
        if (Chara_GetKind(unit->actor) == 1 || Chara_GetKind(unit->actor) == 2) {
            int x = CharaId_GetResourceIndex(unit->charaId) + 6;
            int *q = ((int *)((Script *)unit->script)->base);
            q = (int *)((char *)q + q[x]);
            if (q) {
                const int *p = q;
                q += 9;
                SetHd(unit, (Hd *)p);
                while (*q != -1) {
                    UnitPattern e;
                    ReadUnitPattern(q, e);
                    unit->patterns.push_back(e);
                    q += 25;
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
            char b2[0x100];
            sprintf(b2, s_effect_battle_eb_s_efp, Chara_GetName(unit->kind));
            BattleFilePtr h = (BattleFilePtr)File_Load(b2, 0, 0, -1, 0, 0);
            unit->files.push_back(h);
            EffectSystem_AddPack((int)h, 0, 0);
        }
        LoadCamerasAndLowerFloaters(unit);
        Battle *bt = Battle_Get();
        AddTrapAilment(unit, bt);
        if (unit->kind == CHARA_KIARA) {
            unit->propVisible = 1;
            BattleUnit_LoadProp(unit, (int)s_chr_kia_kia_skull_psp_Im, (int)s_chr_kia_kia_skull_mob, 0.1f);
            BattleProp_LoadUvAnim((BattleProp *)unit->prop, (int)s_chr_kia_kia_skull_Imta);
            BattleProp_PlayMotion((BattleProp *)unit->prop, 0, 1);
            BattleUnit_CreateEffect(unit, 0x335200F, 999, -1, 4, 0x100);
        }
        if (a6 == 2 && unit->kind == CHARA_ROBIN)
            Chara_SetDeathTextures(actor->textures, 1);
    }
}
